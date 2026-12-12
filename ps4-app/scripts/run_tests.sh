#!/usr/bin/env bash
# run_tests.sh — compile and run the portable core unit tests (host compiler),
# and syntax-check the SDL layer against local stubs. No PS4 toolchain needed.
set -euo pipefail
cd "$(dirname "$0")/.."

echo ">> Core unit tests"
cc -I include -std=c11 -Wall -Wextra \
   source/core/i18n.c source/core/catalog.c source/core/app_state.c \
   tests/test_core.c -o /tmp/raoufi_test_core
/tmp/raoufi_test_core

echo
echo ">> Text-shaping engine (FreeType + HarfBuzz, real libs)"
if pkg-config --exists freetype2 && (ldconfig -p 2>/dev/null | grep -q libharfbuzz); then
  HB_LIB="-lharfbuzz"; ldconfig -p 2>/dev/null | grep -q 'libharfbuzz.so ' || HB_LIB="-l:libharfbuzz.so.0"
  cc -I include $(pkg-config --cflags freetype2) -std=c11 -Wall -Wextra \
     source/textshape.c tests/test_shape.c -o /tmp/raoufi_test_shape \
     $HB_LIB -lfreetype -lm
  /tmp/raoufi_test_shape
else
  echo "SKIP: FreeType/HarfBuzz not available on this host"
fi

echo
echo ">> SDL layer syntax check (against host stubs, not real SDL)"
cc -fsyntax-only -std=c11 -Wall -Wextra -I include -I tests/stubs \
   source/main.c source/render.c source/input.c
echo "SDL layer: syntax OK"
