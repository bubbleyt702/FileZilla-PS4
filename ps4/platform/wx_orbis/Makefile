# Native PS4 SDL2 diagnostic build and PKG packaging.
TITLE := FileZilla
VERSION ?= 1.0
TITLE_ID := FZPS40001
CONTENT_ID := IV0000-FZPS40001_00-FILEZILLAPS40001

TOOLCHAIN := $(OO_PS4_TOOLCHAIN)
BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj
OUTPUT_DIR := $(BUILD_DIR)/output
PKG_DIR := $(BUILD_DIR)/pkg
CXX ?= clang++
LD ?= ld.lld
PKGTOOL := $(TOOLCHAIN)/bin/linux/PkgTool.Core
CREATE_GP4 := $(TOOLCHAIN)/bin/linux/create-gp4
TARGET := filezilla
SOURCES := main.cpp local_file_manager.cpp
OBJECTS := $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(SOURCES))
PKG := $(OUTPUT_DIR)/FileZilla.pkg

CXXFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c -O2 -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include -isystem $(TOOLCHAIN)/include/c++/v1 -Wall -Wextra
LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib -lSDL2 -lScePad -lSceUserService -lSceVideoOut -lSceAudioOut -lSceSysmodule -lkernel -lc++ -lc $(TOOLCHAIN)/lib/crt1.o

.PHONY: all clean check-toolchain
all: $(PKG)

check-toolchain:
	@test -n "$(OO_PS4_TOOLCHAIN)" || (echo "OO_PS4_TOOLCHAIN is not set"; exit 1)
	@test -f "$(TOOLCHAIN)/link.x" || (echo "OpenOrbis link.x not found"; exit 1)
	@test -f "$(TOOLCHAIN)/lib/libSDL2.a" || (echo "OpenOrbis SDL2 library not found"; exit 1)
	@test -x "$(TOOLCHAIN)/bin/linux/create-fself" || (echo "create-fself not found"; exit 1)
	@test -x "$(CREATE_GP4)" || (echo "create-gp4 not found"; exit 1)
	@test -x "$(PKGTOOL)" || (echo "PkgTool.Core not found"; exit 1)

$(OBJ_DIR):
	mkdir -p "$@"
$(OUTPUT_DIR):
	mkdir -p "$@"
$(PKG_DIR):
	mkdir -p "$@"

$(OBJ_DIR)/%.o: %.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -o "$@" "$<"

$(OUTPUT_DIR)/$(TARGET).elf: $(OBJECTS) | $(OUTPUT_DIR)
	$(LD) $(OBJECTS) -o "$@" $(LDFLAGS)

$(OUTPUT_DIR)/eboot.bin: $(OUTPUT_DIR)/$(TARGET).elf
	$(TOOLCHAIN)/bin/linux/create-fself -in="$<" -out="$(OUTPUT_DIR)/$(TARGET).oelf" --eboot "$@" --paid 0x3800000000000011
	test -s "$@"

$(PKG): check-toolchain $(OUTPUT_DIR)/eboot.bin sce_sys/param.sfo sce_sys/icon0.png sce_sys/about/right.sprx sce_module/libc.prx sce_module/libSceFios2.prx | $(PKG_DIR) $(OUTPUT_DIR)
	rm -rf "$(PKG_DIR)"
	mkdir -p "$(PKG_DIR)/sce_sys/about" "$(PKG_DIR)/sce_module"
	cp "$(OUTPUT_DIR)/eboot.bin" "$(PKG_DIR)/eboot.bin"
	cp sce_sys/param.sfo sce_sys/icon0.png "$(PKG_DIR)/sce_sys/"
	cp sce_sys/about/right.sprx "$(PKG_DIR)/sce_sys/about/right.sprx"
	cp sce_module/libc.prx sce_module/libSceFios2.prx "$(PKG_DIR)/sce_module/"
	cd "$(PKG_DIR)" && "$(CREATE_GP4)" -out pkg.gp4 --content-id="$(CONTENT_ID)" --files "eboot.bin sce_sys/about/right.sprx sce_sys/param.sfo sce_sys/icon0.png sce_module/libc.prx sce_module/libSceFios2.prx"
	cd "$(PKG_DIR)" && "$(PKGTOOL)" pkg_build pkg.gp4 .
	test -s "$(PKG_DIR)/$(CONTENT_ID).pkg"
	cp "$(PKG_DIR)/$(CONTENT_ID).pkg" "$@"

sce_sys/param.sfo: Makefile
	mkdir -p sce_sys
	"$(PKGTOOL)" sfo_new "$@"
	"$(PKGTOOL)" sfo_setentry "$@" APP_TYPE --type Integer --maxsize 4 --value 1
	"$(PKGTOOL)" sfo_setentry "$@" APP_VER --type Utf8 --maxsize 8 --value "$(VERSION)"
	"$(PKGTOOL)" sfo_setentry "$@" ATTRIBUTE --type Integer --maxsize 4 --value 0
	"$(PKGTOOL)" sfo_setentry "$@" CATEGORY --type Utf8 --maxsize 4 --value gd
	"$(PKGTOOL)" sfo_setentry "$@" CONTENT_ID --type Utf8 --maxsize 48 --value "$(CONTENT_ID)"
	"$(PKGTOOL)" sfo_setentry "$@" DOWNLOAD_DATA_SIZE --type Integer --maxsize 8 --value 0
	"$(PKGTOOL)" sfo_setentry "$@" SYSTEM_VER --type Integer --maxsize 4 --value 0
	"$(PKGTOOL)" sfo_setentry "$@" TITLE --type Utf8 --maxsize 128 --value "$(TITLE)"
	"$(PKGTOOL)" sfo_setentry "$@" TITLE_ID --type Utf8 --maxsize 12 --value "$(TITLE_ID)"
	"$(PKGTOOL)" sfo_setentry "$@" VERSION --type Utf8 --maxsize 8 --value "$(VERSION)"

clean:
	rm -rf "$(BUILD_DIR)" sce_sys/param.sfo
