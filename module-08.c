#include <stdio.h>
#include <stdint.h>

int main (void)
{
    uint8_t flags = 0; 
    // exercise 1
    flags |= (1U << 0); 
    flags |= (1U << 1);
    flags &= ~(1U << 2); 
    flags |= (1U << 3); 

    printf("flags = 0x%02X\n", flags); 

    printf("ASMS: %d\n", (flags >> 0) & 1U); 
    printf("EBS armed: %d\n", (flags >> 1) & 1U);
    printf("TS on: %d\n", (flags >> 2) & 1U);
    printf("RES OK: %d\n", (flags >> 3) & 1U);

    // exercise 2
    uint16_t value = 1000;
    uint16_t packed = (value << 4); 
    uint16_t back = (packed >> 4); 

    printf("packed = 0x%04X\n", packed);
    printf("back = %d\n", back); 

}