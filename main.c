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


// ------- tasking -------
typedef struct {
    unsigned int sp;
} Task;

#define MAX_TASKS 3
#define STACK_SIZE 1024

int current_task = 0;

Task tasks[MAX_TASKS];
unsigned long long task_stacks[MAX_TASKS][STACK_SIZE/8];

unsigned int trap_handler(unsigned int current_sp)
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
        tasks[current_task].sp = current_sp;
        current_task = (current_task + 1) % MAX_TASKS;
        current_sp = tasks[current_task].sp;
    }
    else
    {
        unsigned int cur_mepc = *(unsigned int *)(current_sp);
        *(unsigned int *)(current_sp) = cur_mepc + 4; 
    }
    return current_sp;
}

void task_a(void)
{
    while(1)
    {
        uart_putc('A');
        for(volatile int i = 0; i < 100000; i++);
    }
}

void task_b(void)
{
    while(1)
    {
        uart_putc('B');
        for(volatile int i = 0; i < 100000; i++);
    }
}

void init_task(int task_id, void (*task_fn)())
{
    //cast address to SP -> unsigned int
    unsigned int stack_top = (unsigned int)&task_stacks[task_id][STACK_SIZE/8];

    unsigned int initial_sp = stack_top - (32 + 1) * 4; //(32 gen reg + mepc) * 4 byte each
    
    tasks[task_id].sp = initial_sp;
    unsigned int *stack_ptr = (unsigned int *) initial_sp;
    stack_ptr[0] = (unsigned int)task_fn;
}

int main()
{
    uart_puts("Hello World!\n");
    init_task(2, task_a);
    init_task(1, task_b);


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
