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
    # timer/interrupt setup 
	
	# MTVEC
	la t2, _do_trap
	csrw mtvec, t2
		

	# MSTATUS.mie
    csrr t2, mstatus
	andi t2, t2, 0x8 # 0b1000, (bit 3 MIE enabled)
	csrw mstatus, t2

	# MIE.mtie
	csrr t2, mie
	andi t2, t2, 0x80 # bit 7 set
	csrw mie, t2

	# MTIMECMP 
	li t2, 0x2004000 # hardcoded mtimecmp addr, check sifive docs (why sifive?)
	lw t3, 0(t2)
	li t4, 0x1000
	add t3, t3, t4
	sw t3, 0(t2)
	
    jal ra, main
    
wfi_loop:
    wfi
    j wfi_loop
    
.section .bss
.section .rodata



