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
echo ">> Module tests (config, appmgr, sysinfo, FTP round-trip)"
cc -I include -std=c11 -Wall -Wextra \
   source/config.c source/appmgr.c source/sysinfo.c source/net/ftp.c \
   tests/test_modules.c -o /tmp/raoufi_test_modules -lpthread
/tmp/raoufi_test_modules

echo
echo ">> SDL layer syntax check (against host stubs, not real SDL)"
cc -fsyntax-only -std=c11 -Wall -Wextra -I include -I tests/stubs \
   source/main.c source/render.c source/input.c
echo "SDL layer: syntax OK"
