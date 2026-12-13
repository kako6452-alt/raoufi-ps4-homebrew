# Getting the real RAOUFI PS4 `.pkg`

## Easiest: download the prebuilt package (no tools needed)

The repo builds the `.pkg` in GitHub Actions (real OpenOrbis/PacBrew toolchain)
and publishes it as a Release:

- **Download:** https://github.com/kako6452-alt/raoufi-ps4-homebrew/releases/tag/ps4-pkg
  (`IV0000-RAOU00001_00-RAOUFIHOMEBREW01.pkg`, plus a `.sha256`).

To rebuild after code changes: GitHub → **Actions → Build RAOUFI PS4 PKG → Run
workflow**. When it finishes, the `ps4-pkg` release is replaced with the new
package. The workflow is `.github/workflows/build-pkg.yml`.

> Built and packaged by the toolchain, but **not tested on real PS4 hardware by
> the automated builder** — install and confirm on your console.

---

## Alternative: build locally with PacBrew (Docker)

The `.pkg` cannot be built inside Claude's environment (no PS4 toolchain, no
container runtime, registries blocked). To build it on your own machine, the
easiest path is the **PacBrew** Docker image, which bundles the OpenOrbis
toolchain and PS4 portlibs.

## 0. Prerequisites on your machine

- **Docker** — Docker Desktop (macOS/Windows) or `docker-ce` (Linux), running.
- The RAOUFI repo cloned locally (or just the `ps4-app/` folder).

## 1. One command

From the repo root:

```bash
bash ps4-app/scripts/docker-build.sh
```

This pulls `xfangfang/pacbrew`, mounts `ps4-app/` into the container, and runs
`make sfo && make && make pkg`. The `.pkg` is written back into `ps4-app/` on
your host.

## 2. Or do it manually

```bash
# pull the toolchain image
docker pull xfangfang/pacbrew:latest

# open a shell in the container with the repo mounted
docker run --rm -it -v "$PWD/ps4-app":/work -w /work xfangfang/pacbrew bash

# inside the container:
echo "$OO_PS4_TOOLCHAIN"                 # should print the toolchain path
# ensure the SDL2 portlibs are present (install if missing, per PacBrew docs):
#   pacbrew-pacman -S ps4-sdl2 ps4-sdl2-ttf
make sfo        # -> sce_sys/param.sfo
make            # -> eboot.bin
make pkg        # -> IV0000-RAOU00001_00-RAOUFIHOMEBREW01.pkg
ls -la *.pkg
```

## 3. What the build produces

| File | Made by | Purpose |
|---|---|---|
| `sce_sys/param.sfo` | `make sfo` (PkgTool.Core) | package metadata (title, title-id, version) |
| `eboot.bin` | `make` (clang → ld.lld → create-fself) | the signed homebrew executable |
| `homebrew.gp4` | committed / `make pkg` | package layout description |
| `IV0000-RAOU00001_00-RAOUFIHOMEBREW01.pkg` | `make pkg` (create-gp4 + PkgTool.Core) | the installable package |

## 4. If something fails

- **`OO_PS4_TOOLCHAIN not set`** — you're not in the PacBrew image, or its env
  changed. Run `echo $OO_PS4_TOOLCHAIN` in the container; export it if needed.
- **Linker can't find `-lSDL2` / `-lSDL2_ttf`** — the SDL2 portlibs aren't
  installed in the toolchain. Install them (PacBrew `ps4-sdl2`, `ps4-sdl2-ttf`)
  and re-run.
- **`PkgTool.Core` not found / won't run** — newer OpenOrbis ships it as a
  self-contained binary; if your copy needs it, install a **.NET runtime** in
  the container. `make` (eboot.bin) still works without it; only `make pkg` needs it.
- **clang flag errors** — if your toolchain expects the clang *driver* instead
  of `-cc1`, switch to the commented `CFLAGS` alternative in `ps4-app/Makefile`.

## 5. Install on the PS4 (14.02 + GoldHEN)

1. Copy the `.pkg` to USB (exFAT/FAT32) or host it on your LAN.
2. GoldHEN active → **Debug Settings → Package Installer** (or your usual
   homebrew installer).
3. Install, then launch **RAOUFI PS4 HOMEBREW** and use the controller.

## Honesty note

Nothing in this repo is a pre-built or fake `.pkg`. The package only exists once
you run the build above. The host-side logic (navigation, catalog, English UI
data) is unit-tested (`bash ps4-app/scripts/run_tests.sh`); the on-device
rendering is verified only once you build and run it on your console.
