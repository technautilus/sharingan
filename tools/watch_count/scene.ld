/* Where the machine of machine.cpp has its program and its data. Everything it asks for later comes from the machine. */
ENTRY(main)
SECTIONS
{
    . = 0x42000000;
    .text : { *(.literal .literal.* .iram1.*.literal .iram1.* .text .text.*) }
    . = 0x3C000000;
    .data : { *(.rodata .rodata.* .srodata* .data .data.* .xt_except_table .gcc_except_table*) KEEP(*(.init_array .init_array.*)) }
    .bss : { *(.bss .bss.* COMMON) }
    /* From these objdump knows what is code, and what fills the gaps. */
    .xt.prop 0 : { KEEP(*(.xt.prop .xt.prop.* .gnu.linkonce.prop.*)) }
    .xt.lit 0 : { KEEP(*(.xt.lit .xt.lit.* .gnu.linkonce.p.*)) }
    /DISCARD/ : { *(.comment .debug* .eh_frame*) }
}
