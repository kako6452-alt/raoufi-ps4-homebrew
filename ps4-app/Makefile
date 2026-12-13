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

# Portlib headers (SDL2, SDL2_ttf, FreeType) live under usr/include; base libc
# headers under include. Both are added.
CFLAGS    := -cc1 -triple x86_64-scei-ps4-elf -munwind-tables -std=c11 \
             -fcolor-diagnostics \
             -I$(CDIR)/include -I$(CDIR)/include/c++/v1 \
             -I$(CDIR)/usr/include -I$(CDIR)/usr/include/SDL2 \
             -Iinclude -O2 -DRAOUFI_PS4 -DRAOUFI_VERSION='"1.00"'

# Portlib static libs live under usr/lib; crt + Sce stubs under lib.
LINK_FLAGS := -m elf_x86_64 -pie --script $(CDIR)/link.x \
              --eh-frame-hdr -L$(CDIR)/lib -L$(CDIR)/usr/lib \
              $(CDIR)/lib/crt1.o

# Libraries. SDL2_ttf before its deps (FreeType/png/z/bz2) for static linking.
# Networking (FTP) uses SceNet; POSIX sockets/threads come from the libc layer.
LIBS := -lSDL2_ttf -lSDL2 -lfreetype -lpng16 -lz -lbz2 \
        -lSceNet -lSceNetCtl \
        -lSceVideoOut -lScePad -lSceAudioOut -lSceUserService \
        -lSceSystemService -lSceSysmodule \
        -lkernel -lSceLibcInternal -lc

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
	$(CC) $(CFLAGS) -emit-obj $< -o $@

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

clean:
	rm -f $(OBJS) $(OUT_ELF) $(OUT_OELF) $(EBOOT) $(PKG)

.PHONY: all pkg sfo clean
