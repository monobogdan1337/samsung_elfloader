OUTPUT_FORMAT("elf32-littlearm")
SECTIONS
{
    . = 0x00209FAC;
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