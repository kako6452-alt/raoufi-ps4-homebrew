#!/usr/bin/env bash
# build.sh — build RAOUFI PS4 eboot.bin, then the .pkg.
# Requires: OpenOrbis toolchain (OO_PS4_TOOLCHAIN set) + SDL2/SDL2_ttf portlibs.
set -euo pipefail
cd "$(dirname "$0")/.."

if [ -z "${OO_PS4_TOOLCHAIN:-}" ]; then
  echo "ERROR: set OO_PS4_TOOLCHAIN to your OpenOrbis toolchain root first." >&2
  echo "  export OO_PS4_TOOLCHAIN=/opt/OpenOrbis/PS4Toolchain" >&2
  exit 1
fi

echo ">> Building param.sfo"
make sfo
echo ">> Building eboot.bin"
make
echo ">> Building .pkg"
make pkg
echo ">> Done. Output .pkg is in: $(pwd)"
ls -1 *.pkg 2>/dev/null || echo "(no .pkg produced — check the log above)"
