# Native PS4 VideoOut smoke-test build.
# Requires OpenOrbis toolchain v0.5.4 and clang/lld 18.

TITLE       := FileZilla VideoOut Test
VERSION     := 0.1
TITLE_ID    := FZPS40001
CONTENT_ID  := IV0000-FZPS40001_00-FZVIDEOOUTTEST01

TOOLCHAIN   := $(OO_PS4_TOOLCHAIN)
BUILD_DIR   := build
OBJ_DIR     := $(BUILD_DIR)/obj
OUTPUT_DIR  := $(BUILD_DIR)/output
CC          ?= clang-18
CXX         := clang++-18
LD          := ld.lld-18

TARGET      := videoout-smoke
SOURCES     := videoout_smoke.cpp videoout_renderer.cpp
OBJECTS     := $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(SOURCES))

CXXFLAGS    := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c \
               -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include \
               -isystem $(TOOLCHAIN)/include/c++/v1 -Wall -Wextra
LDFLAGS     := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr \
               -L$(TOOLCHAIN)/lib -lSceVideoOut -lkernel -lc++ -lc \
               $(TOOLCHAIN)/lib/crt1.o

.PHONY: all clean check-toolchain

all: check-toolchain $(OUTPUT_DIR)/eboot.bin

check-toolchain:
	@test -n "$(OO_PS4_TOOLCHAIN)" || (echo "OO_PS4_TOOLCHAIN is not set"; exit 1)
	@test -f "$(TOOLCHAIN)/link.x" || (echo "OpenOrbis link.x not found"; exit 1)
	@test -x "$(TOOLCHAIN)/bin/linux/create-fself" || (echo "create-fself not found"; exit 1)

$(OBJ_DIR):
	mkdir -p "$@"

$(OUTPUT_DIR):
	mkdir -p "$@"

$(OBJ_DIR)/%.o: %.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -o "$@" "$<"

$(OUTPUT_DIR)/$(TARGET).elf: $(OBJECTS) | $(OUTPUT_DIR)
	$(LD) $(OBJECTS) -o "$@" $(LDFLAGS)

$(OUTPUT_DIR)/eboot.bin: $(OUTPUT_DIR)/$(TARGET).elf
	$(TOOLCHAIN)/bin/linux/create-fself -in="$<" -out="$(OUTPUT_DIR)/$(TARGET).oelf" \
		--eboot "$@" --paid 0x3800000000000011

clean:
	rm -rf "$(BUILD_DIR)"
