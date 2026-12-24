#include <stdint.h>

#define UART_BASE_ADDR 0x10000000
#define UART_WRITE_OFFSET 0x00
#define UART_READ_OFFSET 0x05

#define MCAUSE_INT_MASK 0x80000000
#define MTIMECMP_ADDR 0x2004000 

volatile uint32_t * const timer_p = (volatile uint32_t*) MTIMECMP_ADDR;

void trap_handler()
{
    uint32_t mcause_val;
    __asm__ volatile ("csrr %0, mcause" : "=r" (mcause_val));
    if ((mcause_val & MCAUSE_INT_MASK) == MCAUSE_INT_MASK) //took interrupt
    {
		uint32_t next_int;
        switch(mcause_val & ~MCAUSE_INT_MASK)
        {
            case 7: //mtimer interrupt
				next_int = *timer_p;
				next_int += 0x1000;
				*timer_p = next_int;
                break;
            default:
                break;
        }
    }
    else
    {

    }

}

int main(){
    unsigned int scratch;
    __asm__ volatile (  "la %0, _do_trap \n"
                        "csrw mtvec, %0" 
                        : "+r" (scratch)
                        :
                        : "cc"
                    );
    ;
    
    return 0;
}

