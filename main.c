#define UART0_DR ((volatile unsigned char * )(0x10000000))
#define CLINT_BASE (0x2000000)
#define CLINT_MTIMECMP (CLINT_BASE + 0x4000)
#define CLINT_MTIME (CLINT_BASE + 0xbff8)

#define MSTATUS_MIE_EN (1 << 3)
#define MIE_MTIE_EN (1 << 7)

void uart_putc(char c)
{
    *UART0_DR = c;
}

void uart_puts(const char * str)
{
    while(*str)
        uart_putc(*str++);
}

void uart_print_hex(const unsigned int val)
{
    for(int i = 28; i >= 0; i -= 4)
    {
        const char c = ((val >> i) & 0xfU);
        uart_putc( (c < 10) ? ('0' + c) : ('a' + c - 10));
    }
}

void set_next_timer_interrupt(unsigned long increment)
{
    unsigned long long current_time = *(unsigned long long *)(CLINT_MTIME);
    unsigned long long future_time = current_time + increment;
    *(volatile unsigned int *)(CLINT_MTIMECMP) = 0xffffffff;
    *(volatile unsigned int *)(CLINT_MTIMECMP + 4) = future_time >> 32;
    *(volatile unsigned int *)(CLINT_MTIMECMP) = future_time & 0xffffffff;
}

void __attribute__((interrupt("machine"))) trap_handler(void)
{
    unsigned int mcause;
    unsigned int mepc;

    asm volatile("csrr %0, mcause" : "=r"(mcause));
    asm volatile("csrr %0, mepc" : "=r"(mepc));
    
    uart_puts("SLOW_OS MSG: SYSTEM TRAP CAUGHT");
    uart_puts("\nCause code: ");
    uart_print_hex(mcause);
    uart_puts("\nCause instruction: ");
    uart_print_hex(mepc);
    
    if(mcause == 0x80000007)
    {
        uart_puts("\nTimer Interrupt Occurred!\n");
        set_next_timer_interrupt(10000000);
    }
    else
    {
        mepc += 4;
        asm volatile("csrw mepc, %0" : : "r"(mepc));
    }
}

int main()
{
    uart_puts("Hello World!\n");
    
    set_next_timer_interrupt(10000000);
    unsigned int mstatus = MSTATUS_MIE_EN;
    unsigned int mie = MIE_MTIE_EN;
    asm volatile("csrs mstatus, %0" : : "r"(mstatus));
    asm volatile("csrs mie, %0" : : "r"(mie));


    uart_puts("starting ecall\n");
    asm volatile("ecall");
    uart_puts("\nreturned from ecall\n");
    while(1){}
}
