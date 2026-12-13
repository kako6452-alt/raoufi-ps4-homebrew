# ==========================================================================
# RAOUFI PS4 HOMEBREW — OpenOrbis Makefile
#
# Builds the SDL2 homebrew application into eboot.bin, then a .pkg.
# Requires the OpenOrbis PS4 Toolchain and the SDL2 / SDL2_ttf portlibs.
# The EASIEST way to get all of this is the PacBrew environment (see README).
#
# Set OO_PS4_TOOLCHAIN to your toolchain root before running make, e.g.:
#   export OO_PS4_TOOLCHAIN=/opt/OpenOrbis/PS4Toolchain
#
# Targets:
#   make            -> eboot.bin
#   make pkg        -> IV0000-RAOU00001_00-RAOUFIHOMEBREW01.pkg
#   make clean
# ==========================================================================

OO_PS4_TOOLCHAIN ?= $(error Set OO_PS4_TOOLCHAIN to your OpenOrbis toolchain root)

# ---- Package identity ----
TITLE      := RAOUFI PS4 HOMEBREW
TITLE_ID   := RAOU00001
CONTENT_ID := IV0000-$(TITLE_ID)_00-RAOUFIHOMEBREW01
VERSION    := 01.00

# ---- Tooling ----
CC        := clang
LD        := ld.lld
CDIR      := $(OO_PS4_TOOLCHAIN)
# Packaging tool. PacBrew ships it at bin/linux/PkgTool.Core (self-contained,
# no .NET needed); the official toolchain puts it at bin/PkgTool.Core. Override
# on the make command line if yours differs: make PKGTOOL=/path/PkgTool.Core ...
PKGTOOL   ?= $(CDIR)/bin/PkgTool.Core

# Compiler flags mirror the OpenOrbis/PacBrew cmake toolchain (cmake/ps4.cmake):
# clang DRIVER with the FreeBSD target + BSD visibility + the sysroot includes.
# Portlib headers (SDL2, SDL2_ttf, FreeType) live under usr/include.
CFLAGS    := -target x86_64-pc-freebsd12-elf \
             -D__PS4__ -D__OPENORBIS__ -D__ORBIS__ -DPS4 -D__BSD_VISIBLE -D_BSD_SOURCE \
             -fPIC -funwind-tables -std=c11 -O2 -fcolor-diagnostics \
             -isysroot $(CDIR) -isystem $(CDIR)/include \
             -I$(CDIR)/usr/include -I$(CDIR)/usr/include/SDL2 \
             -Iinclude -DRAOUFI_PS4 -DRAOUFI_VERSION='"1.00"'

# Portlib static libs live under usr/lib; crt + Sce stubs under lib.
LINK_FLAGS := -m elf_x86_64 -pie --script $(CDIR)/link.x \
              --eh-frame-hdr -L$(CDIR)/lib -L$(CDIR)/usr/lib \
              $(CDIR)/lib/crt1.o

# Libraries. SDL2_ttf before its deps (FreeType/png/z/bz2) for static linking.
# Networking (FTP) uses SceNet; POSIX sockets/threads come from the libc layer.
# SDL2's own deps (from sdl2.pc): ScePigletv2VSH (GLES), samplerate, SceSysUtil,
# pthread, m. SDL2_ttf precedes freetype/png/z/bz2.
LIBS := -lSDL2_ttf -lSDL2 -lfreetype -lpng16 -lz -lbz2 \
        -lScePigletv2VSH -lsamplerate \
        -lSceNet -lSceNetCtl \
        -lSceVideoOut -lScePad -lSceAudioOut \
        -lSceUserService -lSceSystemService -lSceSysUtil -lSceSysmodule \
        -lpthread -lm -lkernel -lSceLibcInternal -lc

# ---- Sources ----
SRCS := source/main.c source/render.c source/input.c \
        source/config.c source/sysinfo.c source/appmgr.c source/net/ftp.c \
        source/core/i18n.c source/core/catalog.c source/core/app_state.c
OBJS := $(SRCS:.c=.o)

OUT_ELF  := raoufi.elf
OUT_OELF := raoufi.oelf
EBOOT    := eboot.bin
PKG      := $(CONTENT_ID).pkg

all: $(EBOOT)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_OELF): $(OBJS)
	$(LD) $(LINK_FLAGS) -o $(OUT_OELF) $(OBJS) $(LIBS)

$(EBOOT): $(OUT_OELF)
	$(CDIR)/bin/create-fself -in=$(OUT_OELF) -out=$(OUT_ELF) --eboot $(EBOOT) --paid 0x3800000000000011

pkg: $(EBOOT)
	$(PKGTOOL) pkg_build homebrew.gp4 .

sfo:
	$(PKGTOOL) sfo_new sce_sys/param.sfo
	$(PKGTOOL) sfo_setentry sce_sys/param.sfo TITLE_ID --type utf8 --maxsize 12 --value "$(TITLE_ID)"
	$(PKGTOOL) sfo_setentry sce_sys/param.sfo CONTENT_ID --type utf8 --maxsize 48 --value "$(CONTENT_ID)"
	$(PKGTOOL) sfo_setentry sce_sys/param.sfo TITLE --type utf8 --maxsize 128 --value "$(TITLE)"
	$(PKGTOOL) sfo_setentry sce_sys/param.sfo VERSION --type utf8 --maxsize 8 --value "$(VERSION)"
	$(PKGTOOL) sfo_setentry sce_sys/param.sfo APP_VER --type utf8 --maxsize 8 --value "$(VERSION)"
	$(PKGTOOL) sfo_setentry sce_sys/param.sfo CATEGORY --type utf8 --maxsize 4 --value "gd"
	$(PKGTOOL) sfo_setentry sce_sys/param.sfo SYSTEM_VER --type integer --value 0
	$(PKGTOOL) sfo_setentry sce_sys/param.sfo ATTRIBUTE --type integer --value 0
	$(PKGTOOL) sfo_setentry sce_sys/param.sfo DOWNLOAD_DATA_SIZE --type integer --value 0

clean:
	rm -f $(OBJS) $(OUT_ELF) $(OUT_OELF) $(EBOOT) $(PKG)

.PHONY: all pkg sfo clean
