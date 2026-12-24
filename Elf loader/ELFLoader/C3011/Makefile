# Build hook for E2121B

HOOK_GCC_FLAGS = -DINFINEON -DMODEL_C3011  -Wno-int-conversion -mno-unaligned-access -fshort-wchar -I../../include/ -I../C3011/ -Os -fno-pic -T hook.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding
HOOK_OBJCOPY_FLAGS = -O binary -j .text ../../bin/hook_C3011.elf ../../bin/hook_C3011.bin

ELF_LOADER_GCC_FLAGS = -Wno-int-conversion -DINFINEON -DMODEL_C3011 -mfloat-abi=soft -mno-unaligned-access -fshort-wchar -Os -fpie -Wl,--emit-relocs -I../../include/ -I../C3011/ -T ../elfloader.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding
ELF_LOADER_OBJCOPY_FLAGS = -O binary -j .text ../../bin/C3011/el.elf ../../bin/C3011/el.bin

ELF_LOADER_SRCS = ../Infineon/ELFLoaderInfineon.c ../ELFLoaderAPI.c ../GraphicsLib.c ../ELFLoader.c functions.c

all:
	$(GCC) $(HOOK_GCC_FLAGS) -o ../../bin/hook_C3011.elf testmenuhook.c
	$(OBJCOPY) $(HOOK_OBJCOPY_FLAGS)

	$(GCC) $(ELF_LOADER_GCC_FLAGS) -o ../../bin/C3011/el.elf $(ELF_LOADER_SRCS)
	$(OBJCOPY) $(ELF_LOADER_OBJCOPY_FLAGS)