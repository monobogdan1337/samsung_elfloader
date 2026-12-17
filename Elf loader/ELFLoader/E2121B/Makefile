# Build hook for E2121B

HOOK_GCC_FLAGS = -DMODEL_E2121B -Wno-int-conversion -mno-unaligned-access -I../../include/ -I../E2121B/ -Os -fno-pic -T hook.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding
HOOK_OBJCOPY_FLAGS = -O binary -j .text ../../bin/hook_E2121B.elf ../../bin/hook_E2121B.bin

ELF_LOADER_GCC_FLAGS = -DMODEL_E2121B -mno-unaligned-access -Os -fpie -Wl,--emit-relocs -I../../include/ -I../E2121B/ -T ../elfloader.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding
ELF_LOADER_OBJCOPY_FLAGS = -O binary -j .text ../../bin/E2121B/el.elf ../../bin/E2121B/el.bin

ELF_LOADER_SRCS = ../ELFLoaderMain.c ../ELFLoaderAPI.c ../GraphicsLib.c ../ELFLoader.c functions.c

all:
	$(GCC) $(HOOK_GCC_FLAGS) -o ../../bin/hook_E2121B.elf gph2121b.c
	$(OBJCOPY) $(HOOK_OBJCOPY_FLAGS)

	$(GCC) $(ELF_LOADER_GCC_FLAGS) -o ../../bin/E2121B/el.elf $(ELF_LOADER_SRCS)
	$(OBJCOPY) $(ELF_LOADER_OBJCOPY_FLAGS)