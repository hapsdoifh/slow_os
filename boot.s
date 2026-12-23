    .section .text
    .globl _start

_start:
    la gp, __bss_start
    la sp, __stack_end
    la t0, __bss_end
    la t1, __bss_start
bss_clr_loop:
    ble t0, t1, call_main
    addi t0, t0, -4
    sw x0, 0(t0)
    bgt t0, t1, bss_clr_loop

call_main:
    jal ra, main
    
wfi_loop:
    wfi
    j wfi_loop
    
.section .bss
.section .rodata



