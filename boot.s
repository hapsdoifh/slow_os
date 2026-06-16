.section .text
.global _start

.extern trap_handler

_start:
    lui sp, 0x80008
#trap handling
    la t0, trap_handler
    csrw mtvec, t0

    jal ra, main

_loop:
    wfi
    j _loop
