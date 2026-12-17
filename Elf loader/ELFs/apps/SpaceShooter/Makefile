# Build hook for E2121B

PROJECT_NAME = SpaceShooter

EXE_GCC_FLAGS = -mno-unaligned-access -Os -fpie -Wl,--emit-relocs -I../../../include -T ../exe.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding
EXE_OBJCOPY_FLAGS = -O binary -j .text ../../../bin/ELFs/BuildFiles/$(PROJECT_NAME).elf ../../../bin/ELFs/EXE/$(PROJECT_NAME).exe

# Put your source files here
SRCS = main.c

all:
	$(GCC) $(EXE_GCC_FLAGS) -o ../../../bin/ELFs/BuildFiles/$(PROJECT_NAME).elf $(SRCS)
	$(OBJCOPY) $(EXE_OBJCOPY_FLAGS)