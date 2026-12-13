# RAOUFI PS4 HOMEBREW — Native Application

A controller-driven, PlayStation-style **homebrew information & discovery app**
for an already homebrew-enabled PS4 (GoldHEN). Native SDL2 application, built
with the OpenOrbis toolchain into an installable `.pkg`. **English only.**

> **Not a jailbreak.** This app does **not** exploit, bypass security, or execute
> payloads. It displays information (GoldHEN, firmware, homebrew, payload
> directory) and links to official sources. It requires a console that is
> already homebrew-enabled.

Developed by **Afghanistan Boy**.

---

## Build status (honest)

| Part | Status |
|---|---|
| Portable core (i18n, catalog, navigation) | **Tested on host — 79 checks, 0 failures** |
| Userland modules (config, FTP, sysinfo, appmgr) | **Tested on host — 56 checks, 0 failures**, including a live FTP `STOR`→disk→`RETR` round-trip |
| SDL layer (render/input/main) | **Syntax-checked** against stubs; **not** compiled against real SDL2 here |
| `.pkg` | **Not built** — the OpenOrbis toolchain is not available in the authoring environment (build it with `scripts/docker-build.sh`) |

The `.pkg` has **not** been built or verified, so this app is **not yet confirmed
installable**. Build it with the steps below on a machine with the toolchain. No
fake/placeholder `.pkg` is included.

Run the host tests yourself: `bash scripts/run_tests.sh`.

## What's implemented

- 8 tabs: Home, GoldHEN, Firmware, Library, Payloads, Tools, Settings, System
- DualShock 4 input: D-pad move, **✕** select, **◯** back, **L1/R1** tabs, **△** info
- **English** interface (text rendered via SDL_ttf)
- Firmware list 9.00–14.02; every entry shown **Unverified** by default
- Homebrew library with category filter + search; payload **information** directory
- GoldHEN info page linking to the official project
- Settings: accent color, reduce-motion, reset

### Userland modules (new) — modular, run alongside an existing HEN

- **FTP server** (`source/net/ftp.c`) — standard POSIX-socket file server
  (USER/PASS, PWD/CWD/CDUP, PASV, LIST, RETR, STOR, DELE, MKD, RMD, SIZE, QUIT),
  write access bounded to its root with `..`-escape rejection. Toggle from the
  Tools tab (shows ON + port). Not a security component — just networking.
- **System info** (`source/sysinfo.c`) — app version, build date, CPU cores,
  shown in the System tab. Userland facts only.
- **Persistent config** (`source/config.c`) — settings saved to
  `/data/raoufi.cfg` and reloaded on launch (accent, reduce-motion, firmware
  selection, FTP enabled/port).
- **Application management** (`source/appmgr.c`) — launchable-title list with
  title-id validation; launch via the documented system-service API (guarded,
  links `-lSceSystemService`). Launches installed titles only; enables nothing.

These are independent userland components — they do **not** patch the kernel,
disable signature/sandbox checks, inject into other processes, or load kernel
payloads. They assume a console that is already homebrew-enabled.

## Prerequisites

- **OpenOrbis PS4 Toolchain** — https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
- Portlibs: **SDL2**, **SDL2_ttf** (SDL2_ttf pulls in FreeType/png/zlib).
- `clang` / `ld.lld` (LLVM), and a **.NET runtime** for `PkgTool.Core` packaging.

Easiest: the **PacBrew** environment bundles OpenOrbis + these portlibs —
https://github.com/PacBrew/pacbrew-packages (Docker: `xfangfang/pacbrew`).

## Build

**Easiest (Docker/PacBrew)** — one command, from the repo root:

```bash
bash ps4-app/scripts/docker-build.sh     # pulls PacBrew, builds, writes .pkg here
```

See [`docs/BUILD-PKG.md`](../docs/BUILD-PKG.md) for the manual steps and
troubleshooting.

**Native toolchain (if already installed):**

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
   (or your usual homebrew package installer).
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
  run the `.pkg`. The navigation/catalog logic beneath it **is** host-verified.

## Layout

```
ps4-app/
  source/core/     portable, host-tested  (i18n, catalog, app_state)
  source/          SDL layer + modules     (main, render, input,
                                            config, sysinfo, appmgr)
  source/net/      FTP server              (ftp.c)
  include/         headers (core/, net/, config/sysinfo/appmgr)
  assets/fonts/    DejaVu (English/Latin)
  sce_sys/         icon0.png, pic1.png (param.sfo via `make sfo`)
  scripts/         build.sh, run_tests.sh
  tests/           host unit tests (core) + SDL stubs
  Makefile, homebrew.gp4
```
