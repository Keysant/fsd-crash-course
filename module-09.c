#include <stdint.h>
#define GPIOA_ODR (*(volatile uint32_t *)0x48000014u)

int main(void) {
    GPIOA_ODR |= (1u << 5);
}