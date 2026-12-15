# Native PS4 VideoOut smoke-test build and PKG packaging.
TITLE := FileZilla VideoOut Test
VERSION := 0.1
TITLE_ID := FZPS40001
CONTENT_ID := IV0000-FZPS40001_00-FZVIDEOOUTTEST01

TOOLCHAIN := $(OO_PS4_TOOLCHAIN)
BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj
OUTPUT_DIR := $(BUILD_DIR)/output
PKG_DIR := $(BUILD_DIR)/pkg
CXX := clang++-18
LD := ld.lld-18
PKGTOOL ?= $(TOOLCHAIN)/bin/linux/PkgTool.Core
CREATE_GP4 := $(TOOLCHAIN)/bin/linux/create-gp4
TARGET := videoout-smoke
SOURCES := videoout_smoke.cpp videoout_renderer.cpp
OBJECTS := $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(SOURCES))
ICON_SOURCE := sce_sys/icon0.svg

CXXFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include -isystem $(TOOLCHAIN)/include/c++/v1 -Wall -Wextra
LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib -lSceVideoOut -lkernel -lc++ -lc $(TOOLCHAIN)/lib/crt1.o

.PHONY: all clean check-toolchain package
all: package
package: check-toolchain $(OUTPUT_DIR)/$(CONTENT_ID).pkg

check-toolchain:
	@test -n "$(OO_PS4_TOOLCHAIN)" || (echo "OO_PS4_TOOLCHAIN is not set"; exit 1)
	@test -f "$(TOOLCHAIN)/link.x" || (echo "OpenOrbis link.x not found"; exit 1)
	@test -x "$(TOOLCHAIN)/bin/linux/create-fself" || (echo "create-fself not found"; exit 1)
	@test -x "$(CREATE_GP4)" || (echo "create-gp4 not found"; exit 1)
	@test -x "$(PKGTOOL)" || (echo "PkgTool.Core not found"; exit 1)
	@command -v convert >/dev/null || (echo "ImageMagick convert is required"; exit 1)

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

$(OUTPUT_DIR)/$(CONTENT_ID).pkg: $(OUTPUT_DIR)/eboot.bin $(ICON_SOURCE) | $(PKG_DIR) $(OUTPUT_DIR)
	rm -rf "$(PKG_DIR)"
	mkdir -p "$(PKG_DIR)/sce_sys/about"
	cp "$(OUTPUT_DIR)/eboot.bin" "$(PKG_DIR)/eboot.bin"
	convert "$(ICON_SOURCE)" -resize 512x512^ -gravity center -extent 512x512 "$(PKG_DIR)/sce_sys/icon0.png"
	touch "$(PKG_DIR)/sce_sys/about/right.sprx"
	cd "$(PKG_DIR)" && "$(PKGTOOL)" sfo_new sce_sys/param.sfo
	cd "$(PKG_DIR)" && "$(PKGTOOL)" sfo_setentry sce_sys/param.sfo APP_TYPE --type Integer --maxsize 4 --value 1
	cd "$(PKG_DIR)" && "$(PKGTOOL)" sfo_setentry sce_sys/param.sfo APP_VER --type Utf8 --maxsize 8 --value "$(VERSION)"
	cd "$(PKG_DIR)" && "$(PKGTOOL)" sfo_setentry sce_sys/param.sfo ATTRIBUTE --type Integer --maxsize 4 --value 0
	cd "$(PKG_DIR)" && "$(PKGTOOL)" sfo_setentry sce_sys/param.sfo CATEGORY --type Utf8 --maxsize 4 --value gd
	cd "$(PKG_DIR)" && "$(PKGTOOL)" sfo_setentry sce_sys/param.sfo CONTENT_ID --type Utf8 --maxsize 48 --value "$(CONTENT_ID)"
	cd "$(PKG_DIR)" && "$(PKGTOOL)" sfo_setentry sce_sys/param.sfo DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
	cd "$(PKG_DIR)" && "$(PKGTOOL)" sfo_setentry sce_sys/param.sfo SYSTEM_VER --type Integer --maxsize 4 --value 0
	cd "$(PKG_DIR)" && "$(PKGTOOL)" sfo_setentry sce_sys/param.sfo TITLE --type Utf8 --maxsize 128 --value "$(TITLE)"
	cd "$(PKG_DIR)" && "$(PKGTOOL)" sfo_setentry sce_sys/param.sfo TITLE_ID --type Utf8 --maxsize 12 --value "$(TITLE_ID)"
	cd "$(PKG_DIR)" && "$(PKGTOOL)" sfo_setentry sce_sys/param.sfo VERSION --type Utf8 --maxsize 8 --value "$(VERSION)"
	cd "$(PKG_DIR)" && "$(CREATE_GP4)" -out pkg.gp4 --content-id="$(CONTENT_ID)" --files "eboot.bin sce_sys/about/right.sprx sce_sys/param.sfo sce_sys/icon0.png"
	cd "$(PKG_DIR)" && "$(PKGTOOL)" pkg_build pkg.gp4 .
	test -s "$(PKG_DIR)/$(CONTENT_ID).pkg"
	cp "$(PKG_DIR)/$(CONTENT_ID).pkg" "$@"

clean:
	rm -rf "$(BUILD_DIR)"
