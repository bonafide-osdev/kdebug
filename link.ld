SECTIONS
{
	.text 0x400000 :
	{
		/* start.s begins with the header the kernel looks for */
		start.o(.text)
		*(.text)
		*(.text.*)
		*(.gnu.linkonce.t.*)
	}
	.rodata :
	{
		*(.rodata)
		*(.rodata.*)
		*(.gnu.linkonce.r.*)
	}
	.data :	
	{
		*(.data)
		*(.data.*)
	}


	start_of_bss = . ;
	.bss :
	{
		*(.bss)
		*(.bss.*)
		*(COMMON)
	}
	end_of_bss = . ;

	/DISCARD/ :
	{
		*(.comment)
		*(.note*)
		*(.eh_frame)
	}
}
