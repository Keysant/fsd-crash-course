#include <stdio.h>

typedef enum { SKIDPAD, AUTOCROSS, TRACKDRIVE } mission_t;

typedef struct {
    float speed;
    
} car_t;

void print_car(const car_t *c)
{
    printf("speed: %.1f\n", c->speed);
    // print the other three the same way
}

int main(void)
{
    // exercise 1
    car_t car;
    car.speed = 12.5;
    // fill in the other three
    print_car(&car);

    return 0;
}