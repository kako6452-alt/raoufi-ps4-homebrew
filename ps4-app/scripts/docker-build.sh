#!/usr/bin/env bash
# docker-build.sh — build the RAOUFI PS4 .pkg inside the PacBrew container.
#
# PacBrew (https://github.com/PacBrew/pacbrew-packages) ships the OpenOrbis
# toolchain + PS4 portlibs (SDL2, SDL2_ttf -> FreeType/png/zlib). Run this from
# a machine that has Docker installed and can reach Docker Hub.
#
# Usage (from the repo root or ps4-app/):
#   bash ps4-app/scripts/docker-build.sh
#
# It mounts the ps4-app/ folder into the container and runs the Makefile. The
# resulting .pkg is written back to ps4-app/ on your host.
set -euo pipefail

IMAGE="${PACBREW_IMAGE:-xfangfang/pacbrew:latest}"

# Resolve the ps4-app directory (this script lives in ps4-app/scripts/).
APP_DIR="$(cd "$(dirname "$0")/.." && pwd)"
echo ">> App dir : $APP_DIR"
echo ">> Image   : $IMAGE"

if ! command -v docker >/dev/null 2>&1; then
  echo "ERROR: docker is not installed. Install Docker Desktop (Mac/Windows) or docker-ce (Linux)." >&2
  exit 1
fi
if ! docker info >/dev/null 2>&1; then
  echo "ERROR: the Docker daemon is not running. Start Docker and retry." >&2
  exit 1
fi

echo ">> Pulling $IMAGE (first run only)"
docker pull "$IMAGE"

echo ">> Building inside the container"
docker run --rm -v "$APP_DIR":/work -w /work "$IMAGE" bash -lc '
  set -e
  echo "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN:-<unset>}"
  [ -n "${OO_PS4_TOOLCHAIN:-}" ] || { echo "OO_PS4_TOOLCHAIN not set in image"; exit 2; }
  # SDL2 + SDL2_ttf portlibs must exist in the toolchain. If this grep fails,
  # install them with PacBrew (e.g. pacbrew-pacman -S ps4-sdl2 ps4-sdl2-ttf)
  # per https://github.com/PacBrew/pacbrew-packages, then re-run.
  ls "$OO_PS4_TOOLCHAIN"/lib/libSDL2* >/dev/null 2>&1 || echo "WARN: SDL2 portlib not found in toolchain lib/"
  make clean || true
  make sfo
  make
  make pkg
  echo "---- artifacts ----"
  ls -la *.pkg eboot.bin sce_sys/param.sfo 2>/dev/null || true
'

echo ">> Done. Look for the .pkg in: $APP_DIR"
ls -la "$APP_DIR"/*.pkg 2>/dev/null || echo "(no .pkg produced — read the container log above for the failing step)"
