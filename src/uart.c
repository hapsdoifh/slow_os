#include <stdint.h>
#include <sys/types.h>

#define UART_BASE_ADDR 0x10000000
#define UART_WRITE_OFFSET 0x00
#define UART_READ_OFFSET 0x05

void uart_putc(uint8_t c)
{
	volatile uint8_t * const uart_p = (volatile uint8_t *) UART_BASE_ADDR;
	*uart_p = c;
}

void uart_puts(uint_t c)
{
	volatile uint8_t * const uart_p = (volatile uint8_t *) UART_BASE_ADDR; //8 bytes so it's fine
	
}


