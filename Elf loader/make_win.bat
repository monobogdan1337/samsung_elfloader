

echo Compiling getPropertyHook


"windows-arm-none-eabi/bin/arm-none-eabi-gcc.exe" -DMODEL_C3222 -Wno-int-conversion -mno-unaligned-access -Os -fno-pic -T hook.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding -o bin/hook.elf getPropertyHook.c
"windows-arm-none-eabi/bin/arm-none-eabi-objcopy.exe" -O binary -j .text bin/hook.elf bin/hook.bin

"windows-arm-none-eabi/bin/arm-none-eabi-gcc.exe" -DMODEL_C3222 -mno-unaligned-access -Os -fpie -T elfloader.ld -march=armv4t -mthumb -mlittle-endian -nostartfiles -ffreestanding -o bin/el.elf elfloader.c
"windows-arm-none-eabi/bin/arm-none-eabi-objcopy.exe" -O binary -j .text bin/el.elf bin/el.bin