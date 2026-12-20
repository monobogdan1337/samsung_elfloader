# Location. Tweak it if you need.
export TOOLCHAIN_DIR = D:/windows-arm-none-eabi/bin/
export GCC = $(TOOLCHAIN_DIR)arm-none-eabi-gcc.exe
export OBJCOPY = $(TOOLCHAIN_DIR)arm-none-eabi-objcopy.exe

HOOK_GCC_FLAGS = -DMODEL_C3222 -Wno-int-conversion -mno-unaligned-access -Iinclude/ -Os -fno-pic -T ELFLoader/hook.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding
HOOK_OBJCOPY_FLAGS = -O binary -j .text bin/hook.elf bin/hook.bin

ELF_LOADER_GCC_FLAGS = -DMODEL_E2121B -lm -mfloat-abi=soft -mno-unaligned-access -Os -fpie -Wl,--emit-relocs -Iinclude/ -IELFLoader/E2121B -T ELFLoader/elfloader.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding
ELF_LOADER_OBJCOPY_FLAGS = -O binary -j .text bin/el.elf bin/el.bin

ELF_LOADER_SRCS = ELFLoader/main.c ELFLoader/loader.c ELFLoader/C3222/functions.c

all: infineon

swift:
	echo Compiling for SWIFT platform
	echo Compiling for E2121B
	$(MAKE) -C ELFLoader/E2121B/

	echo Compiling for S5610
	$(MAKE) -C ELFLoader/S5610/

infineon:
	echo Compiling for Infineon platform
	echo Compiling for C3011
	$(MAKE) -C ELFLoader/C3011/