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
CFLAGS    := -cc1 -triple x86_64-scei-ps4-elf -munwind-tables -std=c11 \
             -fcolor-diagnostics -I$(CDIR)/include -I$(CDIR)/include/c++/v1 \
             -I$(CDIR)/include/SDL2 -Iinclude -O2 -DRAOUFI_PS4 -DRAOUFI_VERSION='"1.00"'
# When using the clang driver instead of -cc1, the typical flags are:
#   -target x86_64-pc-freebsd-elf -fPIC -funwind-tables -I$(CDIR)/include ...
# Both styles exist in the wild; adjust to match your toolchain docs.

LINK_FLAGS := -m elf_x86_64 -pie --script $(CDIR)/link.x \
              --eh-frame-hdr -L$(CDIR)/lib \
              $(CDIR)/lib/crt1.o

# Libraries. The exact set depends on your portlib build. Text rendering uses
# SDL2 + SDL2_ttf (FreeType). Networking (FTP) + POSIX threads/sockets come
# from SceNet + the POSIX portlib; adjust these names to your toolchain if the
# linker can't find sockets/pthreads.
LIBS := -lSDL2 -lSDL2_ttf -lfreetype -lpng16 -lz \
        -lSceNet -lSceNetCtl -lScePosix \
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
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_OELF): $(OBJS)
	$(LD) $(LINK_FLAGS) -o $(OUT_OELF) $(OBJS) $(LIBS)

$(EBOOT): $(OUT_OELF)
	$(CDIR)/bin/create-fself -in=$(OUT_OELF) -out=$(OUT_ELF) --eboot $(EBOOT) --paid 0x3800000000000011

pkg: $(EBOOT)
	$(CDIR)/bin/create-gp4 -out homebrew.gp4 --content-id $(CONTENT_ID) \
		--files "eboot.bin sce_sys/param.sfo sce_sys/icon0.png sce_sys/pic1.png assets"
	$(CDIR)/bin/PkgTool.Core pkg_build homebrew.gp4 .

sfo:
	$(CDIR)/bin/PkgTool.Core sfo_new sce_sys/param.sfo
	$(CDIR)/bin/PkgTool.Core sfo_setentry sce_sys/param.sfo TITLE_ID --type utf8 --maxsize 12 --value "$(TITLE_ID)"
	$(CDIR)/bin/PkgTool.Core sfo_setentry sce_sys/param.sfo CONTENT_ID --type utf8 --maxsize 48 --value "$(CONTENT_ID)"
	$(CDIR)/bin/PkgTool.Core sfo_setentry sce_sys/param.sfo TITLE --type utf8 --maxsize 128 --value "$(TITLE)"
	$(CDIR)/bin/PkgTool.Core sfo_setentry sce_sys/param.sfo VERSION --type utf8 --maxsize 8 --value "$(VERSION)"

clean:
	rm -f $(OBJS) $(OUT_ELF) $(OUT_OELF) $(EBOOT) $(PKG)

.PHONY: all pkg sfo clean
