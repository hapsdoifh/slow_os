OUTPUT_ARCH("riscv")
ENTRY("_start")

SECTIONS
{
    . = 0x80000000;
    .text : {*(.text)}
    .data : {*(.data)}
    .bss : {
        . = ALIGN(4);
        __bss_start = .;
        *(.bss)
        . = ALIGN(4);
        __bss_end = .;
    }
    /* 0x4000 = 2^(3*4 + 2) = 16 KB */
    .stack : {
        . = ALIGN(16);
        __stack_start = .;
        . += 0x4000;
        __stack_end = .;
    }
}
