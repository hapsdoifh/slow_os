#include <stdint.h>

int main(){
    int i = 20;
    char b = 'A';
    volatile uint8_t * p = (volatile uint8_t *) 0x10000000;
    while(i > 0){
        b += 1;
        i -= 1;
        *p = b;
    }

    return 0;
}

