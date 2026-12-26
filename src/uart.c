#include <stdint.h>

#define UART_BASE_ADDR 0x10000000
#define UART_WRITE_OFFSET 0x00
#define UART_READ_OFFSET 0x05

void uart_putc(uint8_t c)
{
	volatile uint8_t * const uart_p = (volatile uint8_t *) UART_BASE_ADDR;
	*uart_p = c;
}

void uart_puts(const uint8_t * str_buf, uint32_t size)
{
	// volatile uint8_t * const uart_p = (volatile uint8_t *) UART_BASE_ADDR; //8 bytes so it's fine
	for(int i = 0; i < size; i++)
	{
		uart_putc(str_buf[i]);
	}
}


