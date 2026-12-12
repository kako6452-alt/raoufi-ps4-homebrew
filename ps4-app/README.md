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
| Portable core (i18n, catalog, navigation) | **Tested on host — 135 checks, 0 failures** |
| Text-shaping engine (FreeType + HarfBuzz + bidi-lite) | **Compiled & run on host against real FreeType + HarfBuzz — 23 checks, 0 failures; Arabic letter-joining verified** (contextual-form substitution) |
| SDL layer (render/input/main) | **Syntax-checked** against stubs; **not** compiled against real SDL2 here |
| `.pkg` | **Not built** — the OpenOrbis toolchain is not available in the authoring environment |

The `.pkg` has **not** been built or verified, so this app is **not yet confirmed
installable**. Build it with the steps below on a machine with the toolchain. No
fake/placeholder `.pkg` is included (requirement respected).

Run the host tests yourself: `bash scripts/run_tests.sh`.

## What's implemented

- 8 tabs: Home, GoldHEN, Firmware, Library, Payloads, Tools, Settings, System
- DualShock 4 input: D-pad move, **✕** select, **◯** back, **L1/R1** tabs, **△** info
- **English and Arabic only.** Arabic is right-to-left with **connected letters**
  (HarfBuzz shaping) — see "Arabic text" below
- Firmware list 9.00–14.02; every entry shown **Unverified** by default
- Homebrew library with category filter + search; payload **information** directory
- GoldHEN info page linking to the official project
- Settings: language, accent color, reduce-motion

## Arabic text (requirement #3)

`source/textshape.c` is a real shaping pipeline, not a placeholder:

1. **HarfBuzz** shapes each run against the font's GSUB, so Arabic letters take
   their initial / medial / final **connected** forms. The host test proves this:
   isolated glyph ids are replaced by contextual ones for a joined word.
2. **bidi-lite** orders runs right-to-left and keeps embedded Latin/number runs
   left-to-right. This is the **"equivalent solution"** your brief allowed in
   place of FriBidi, and it is unit-tested. (You can swap in FriBidi later; the
   run-segmentation point is isolated in `textshape.c`.)
3. **FreeType** rasterizes each shaped glyph by index; `render.c` uploads the
   bitmaps as SDL textures.

The bundled **DejaVu Sans** maps Arabic and carries the joining tables, so Arabic
renders out of the box. For nicer Arabic, drop `Amiri-Regular.ttf` or a Noto
Arabic font into `assets/fonts/` (render.c prefers it). See `assets/fonts/README.md`.

## Prerequisites

- **OpenOrbis PS4 Toolchain** — https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
- Portlibs: **SDL2**, **HarfBuzz**, **FreeType** (pull in png/zlip/bz2).
  `SDL2_ttf` is **not** used.
- `clang` / `ld.lld` (LLVM)

Easiest: the **PacBrew** environment bundles OpenOrbis + these portlibs —
https://github.com/PacBrew/pacbrew-packages (Docker: `xfangfang/pacbrew`).

## Build

```bash
export OO_PS4_TOOLCHAIN=/opt/OpenOrbis/PS4Toolchain
cd ps4-app
bash scripts/build.sh          # sfo -> eboot.bin -> .pkg
# (or: make sfo && make && make pkg)
```

Output: `IV0000-RAOU00001_00-RAOUFIHOMEBREW01.pkg`. If your toolchain uses the
clang **driver** flags rather than `-cc1`, see the commented alternative in the
`Makefile`. `LIBS` names may need minor tweaks to match your portlib build.

## Install on PS4 (firmware 14.02 + GoldHEN)

Your console is already on 14.02 with GoldHEN, so there is nothing to exploit —
just install the package like any homebrew:

1. Copy the `.pkg` to a USB drive (exFAT/FAT32), or host it on your LAN.
2. On the PS4 with GoldHEN active, open **Debug Settings → Package Installer**
   (or your usual homebrew package installer / remote-pkg tool).
3. Select the `.pkg` and install it.
4. Launch **RAOUFI PS4 HOMEBREW** from the home screen; navigate with the
   controller (D-pad, ✕, ◯, L1/R1).

## Honesty rules baked in

- No firmware is marked **Verified** in `catalog.c` (`verified = 0` for all).
- The payload section is an **information directory** (names + official links).
  Nothing is hosted, downloaded, or executed.
- The GoldHEN page links to the official project; no exploit entrypoints or
  payload-injection steps.

## What remains unverified

- The SDL rendering/input layer is unbuilt here (no SDL2 in the authoring env);
  expect to resolve minor `LIBS`/flag details on the first real compile.
- On-device appearance (actual pixels on a TV) is unverified until you build and
  run the `.pkg`. The shaping/ordering logic beneath it **is** host-verified.

## Layout

```
ps4-app/
  source/core/     portable, host-tested  (i18n, catalog, app_state)
  source/          SDL layer + shaping     (main, render, input, textshape)
  include/         headers (+ hb_min.h: minimal HarfBuzz ABI)
  assets/fonts/    DejaVu (Latin + Arabic) + notes
  sce_sys/         icon0.png, pic1.png (param.sfo via `make sfo`)
  scripts/         build.sh, run_tests.sh
  tests/           host unit tests (core + shaping) + SDL stubs
  Makefile, homebrew.gp4
```
