# Build hook for S5610

HOOK_GCC_FLAGS = -DMODEL_S5610 -Wno-int-conversion -mno-unaligned-access -I../../include/ -I../S5610/ -Os -fno-pic -T hook.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding
HOOK_OBJCOPY_FLAGS = -O binary -j .text ../../bin/hook_S5610.elf ../../bin/hook_S5610.bin

ELF_LOADER_GCC_FLAGS = -DMODEL_S5610 -mno-unaligned-access -Os -fpie -Wl,--emit-relocs -I../../include/ -I../S5610/ -T ../elfloader.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding
ELF_LOADER_OBJCOPY_FLAGS = -O binary -j .text ../../bin/S5610/el.elf ../../bin/S5610/el.bin

ELF_LOADER_SRCS = ../ELFLoaderMain.c ../ELFLoaderAPI.c ../GraphicsLib.c ../ELFLoader.c functions.c

all:
	$(GCC) $(HOOK_GCC_FLAGS) -o ../../bin/hook_S5610.elf gphs5610.c
	$(OBJCOPY) $(HOOK_OBJCOPY_FLAGS)

	$(GCC) $(ELF_LOADER_GCC_FLAGS) -o ../../bin/S5610/el.elf $(ELF_LOADER_SRCS)
	$(OBJCOPY) $(ELF_LOADER_OBJCOPY_FLAGS)