OUTPUT_FORMAT("elf32-littlearm")
SECTIONS
{
    . = 0x9038CECC;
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