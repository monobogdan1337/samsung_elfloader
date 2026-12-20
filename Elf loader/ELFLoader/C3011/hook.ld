OUTPUT_FORMAT("elf32-littlearm")
SECTIONS
{
    . = 0x402B9688;
	.text : {
		*(.hook)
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