OUTPUT_FORMAT("elf32-littlearm")
SECTIONS
{
    . = 0xE0175928;
	.text : {
		*(.text*)
		*(.helper*)
		*(.rodata*)
		*(.data)
		*(.bss)
	}
	
	/DISCARD/ : {
		*(.ARM.*)
		*(.comment*)
		
	}
	
}