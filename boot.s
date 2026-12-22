    .section .text
    .globl _start

_start:
    la gp, __bss_start
    la sp, __stack_start 
    lui t0, 0x4 #t0 <- 0x4000
    la t1, __bss_start
    add t0, t1, t0  #t0 <- bss_start + 0x4000
bss_clr_loop:
    addi t0, t0, -4
    sw x0, 0(t0)
    bge t0, t1, bss_clr_loop

    jal ra, main
    
.section .bss
.section .rodata



