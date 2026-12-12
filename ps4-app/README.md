# RAOUFI PS4 HOMEBREW — Native Application

A controller-driven, PlayStation-style **homebrew information & discovery app**
for an already homebrew-enabled PS4 (GoldHEN). Native SDL2 application, built
with the OpenOrbis toolchain into an installable `.pkg`.

> **Not a jailbreak.** This app does **not** exploit, bypass security, or execute
> payloads. It displays information (GoldHEN, firmware, homebrew, payload
> directory) and links to official sources. It requires a console that is
> already homebrew-enabled.

Developed by **Afghanistan Boy**.

---

## Build status (honest)

| Part | Status |
|---|---|
| Portable core (i18n, catalog, navigation) | **Tested on host — 188 checks, 0 failures** (`scripts/run_tests.sh`) |
| SDL layer (render/input/main) | **Syntax-checked** against stubs; **not** compiled against real SDL2 here |
| `.pkg` | **Not built** — the OpenOrbis toolchain is not available in the authoring environment |

The `.pkg` has **not** been built or verified, so this app is **not yet confirmed
installable**. Build it with the steps below on a machine with the toolchain, then
it becomes installable. No fake/placeholder `.pkg` is included.

## What's implemented

- 8 tabs: Home, GoldHEN, Firmware, Library, Payloads, Tools, Settings, System
- DualShock 4 input: D-pad move, **✕** select, **◯** back, **L1/R1** tabs, **△** info
- Three languages (English, Persian, Swedish) with RTL layout for Persian
- Firmware list 9.00–14.02; every entry shown **Unverified** by default (the app
  verifies nothing — see "Honesty rules")
- Homebrew library with category filter + search; payload **information** directory
- GoldHEN info page (version/compat/resources) linking to the official project
- Settings: language, accent color, reduce-motion

## Prerequisites

- **OpenOrbis PS4 Toolchain** — https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
- **SDL2 + SDL2_ttf portlibs** (pull in freetype/png/zlib)
- `clang` / `ld.lld` (LLVM)

The simplest way to get all of this is the **PacBrew** environment, which bundles
OpenOrbis + portlibs (SDL2, SDL2_ttf): https://github.com/PacBrew/pacbrew-packages
(a Docker image is available: `xfangfang/pacbrew`).

## Build

```bash
# 1. Point to your toolchain
export OO_PS4_TOOLCHAIN=/opt/OpenOrbis/PS4Toolchain

# 2. From the ps4-app/ folder:
make sfo      # generate sce_sys/param.sfo
make          # compile -> eboot.bin
make pkg      # package  -> IV0000-RAOU00001_00-RAOUFIHOMEBREW01.pkg

# Or all at once:
bash scripts/build.sh
```

If your toolchain uses the clang **driver** flags rather than `-cc1`, see the
commented alternative in the `Makefile` (`CFLAGS`). Library names under `LIBS`
may need small tweaks to match how your portlibs were built.

## Install on PS4 (after a successful build)

1. Copy the `.pkg` to a USB drive or host it on your LAN.
2. On your homebrew-enabled PS4 (GoldHEN active), use your usual package
   installer (e.g. Debug Settings → Package Installer, or a homebrew installer)
   to install it.
3. Launch **RAOUFI PS4 HOMEBREW** from the home screen.

(These are the normal steps for any homebrew `.pkg`; this project adds nothing to
the install/enable process.)

## Test (no toolchain needed)

```bash
bash scripts/run_tests.sh
```

Runs the portable-core unit tests and the SDL-layer syntax check.

## Honesty rules baked in

- No firmware is marked **Verified** in `catalog.c` (`verified = 0` for all). The
  firmware page shows "Unverified — community-reported" until you confirm a
  version against the official project and set it yourself.
- The payload section is an **information directory** (names + official links).
  Nothing is hosted, downloaded, or executed.
- The GoldHEN page links to the official project and gives high-level guidance;
  it contains no exploit entrypoints or payload-injection steps.

## Known limitations

- **Persian shaping.** SDL_ttf has no complex-script shaping, so Persian glyphs
  are not joined and bidi is not applied. English/Swedish render correctly.
  Correct Persian requires HarfBuzz + FriBidi via the `shape_fa()` hook in
  `render.c`. See `assets/fonts/README.md`.
- The SDL layer is unbuilt here; expect to resolve minor `LIBS`/flag details for
  your specific toolchain + portlib build on the first compile.
- Opening a project page in the PS4 web browser from within the app
  (`sceSystemServiceLaunchWebBrowser`) is not wired up; links are shown as text.

## Layout

```
ps4-app/
  source/core/     portable, host-tested  (i18n, catalog, app_state)
  source/          SDL layer              (main, render, input)
  include/         headers
  assets/fonts/    DejaVu (Latin) + Persian font notes
  sce_sys/         icon0.png, pic1.png (param.sfo via `make sfo`)
  scripts/         build.sh, run_tests.sh
  tests/           host unit tests + SDL stubs
  Makefile, homebrew.gp4
```
