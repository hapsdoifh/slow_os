#include <stdint.h>

#define UART_BASE_ADDR 0x10000000
#define UART_WRITE_OFFSET 0x00
#define UART_READ_OFFSET 0x05

void trap_handler()
{
    uint32_t mcause_val;
    __asm__ volatile ("csrr %0, mcause" : "=r" (mcause_val));
    // __asm__ volatile ("csrw mtvec %0", "r" ());
}

int main(){
    // __asm__ volatile ("csrw mtvec %0", "r" ());
    
    return 0;
}

