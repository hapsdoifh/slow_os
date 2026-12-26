#include <stdint.h>

#define UART_BASE_ADDR 0x10000000
#define UART_WRITE_OFFSET 0x00
#define UART_READ_OFFSET 0x05

#define MCAUSE_INT_MASK 0x80000000
#define MTIMECMP_ADDR 0x2004000 

#define TASK_STACK_SIZE 1024

volatile uint32_t * const timer_p = (volatile uint32_t*) MTIMECMP_ADDR;

typedef struct task_control_block {
    uint32_t process_id;
    uint32_t * stack_top;
    uint32_t * current_sp;
    //TODO: add IPC related datastructures
} s_tcb;

typedef struct linked_list s_ll;

typedef struct linked_list {
    s_ll * next;
    s_tcb * curr_tcb;
} s_ll;

//static allocation for now
uint32_t task_a_stack[TASK_STACK_SIZE];
uint32_t task_b_stack[TASK_STACK_SIZE];

void schedule_task() {
	
}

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
                schedule_task();
                break;
            default:
                break;
        }
    }
    else
    {

    }

}

void task_a(void)
{
	int a = 10;
	int b = 20;
	while(1)
	{
		int c = a;
		a = b;
		b = c;
	}
}

void task_b(void)
{
	int a = 10;
	int b = 20;
	while(1)
	{
		int c = a;
		a = b;
		b = c;
	}
}

int main(){
    
    return 0;
}

