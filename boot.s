.section .text
.global _start

_start:
    lui sp, 0x80008
    jal ra, main

_loop:
    wfi
    j _loop
