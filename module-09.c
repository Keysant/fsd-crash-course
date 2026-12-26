#include <stdint.h> 

#define MY_REG (*(volatile uint32_t *)0x4001000)

int main (void) {
    MY_REG |= (1u << 2); 
    MY_REG &= ~(1u << 7); 
    if (MY_REG & (1u << 0))
    {

    }
}