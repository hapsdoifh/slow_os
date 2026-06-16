#define UART0_DR ((volatile unsigned char * )(0x10000000))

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
    while(1);
}

int main()
{
    uart_puts("Hello World!\n");
    uart_puts("starting interrupt\n");
    asm volatile("ecall");
}
