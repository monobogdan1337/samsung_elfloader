OUTPUT_FORMAT("elf32-littlearm")
SECTIONS
{
    . = 0x0;
	.text : {
        *(.elfentry*) /* elfentry function should be first in file */
		. = ALIGN(4);
		*(.text*)
        *(.rodata*)
        *(.data*)
		*(.bss)
	}
	
	/DISCARD/ : {
		*(.ARM.*)
		*(.comment*)
	}
	
}