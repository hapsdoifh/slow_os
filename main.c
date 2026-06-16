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

int main()
{
    uart_puts("Hello World!\n");
}
