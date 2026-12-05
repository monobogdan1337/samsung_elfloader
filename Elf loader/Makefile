# Location. Tweak it if you need.
TOOLCHAIN_DIR = D:/windows-arm-none-eabi/bin/
GCC = $(TOOLCHAIN_DIR)arm-none-eabi-gcc.exe
OBJCOPY = $(TOOLCHAIN_DIR)arm-none-eabi-objcopy.exe

HOOK_GCC_FLAGS = -DMODEL_C3222 -Wno-int-conversion -mno-unaligned-access -Iinclude/ -Os -fno-pic -T ELFLoader/hook.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding
HOOK_OBJCOPY_FLAGS = -O binary -j .text bin/hook.elf bin/hook.bin

ELF_LOADER_GCC_FLAGS = -DMODEL_C3222 -mno-unaligned-access -Os -fpie -Wl,--emit-relocs -Iinclude/ -T ELFLoader/elfloader.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding
ELF_LOADER_OBJCOPY_FLAGS = -O binary -j .text bin/el.elf bin/el.bin

ELF_LOADER_SRCS = ELFLoader/main.c ELFLoader/loader.c ELFLoader/C3222/functions.c

all:
	echo Compiling hook
	$(GCC) $(HOOK_GCC_FLAGS) -o bin/hook.elf ELFLoader/getPropertyHook.c
	$(OBJCOPY) $(HOOK_OBJCOPY_FLAGS)
	echo Compiling el.bin
	$(GCC) $(ELF_LOADER_GCC_FLAGS) -o bin/el.elf $(ELF_LOADER_SRCS)
	$(OBJCOPY) $(ELF_LOADER_OBJCOPY_FLAGS)