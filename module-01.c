#include <stdio.h>

int main()
{
    // Module 1: hello team
    printf("Ankit Kumar\n");
    printf("Formula SAE Driverless\n");

    // Module 1: car status
    int speed_kmh = 60;
    float steering_angle = -12.5;
    char gear = 'D';
    printf("Speed:          %d km/h\n", speed_kmh);
    printf("Steering angle: %.1f\n", steering_angle);
    printf("Gear:           %c\n", gear);

    // Module 1: average lap time
    int total = 61 + 58 + 60;
    int avg_int = total / 3;
    float avg_float = total / 3.0f;
    printf("avg time (int):   %ds\n", avg_int);
    printf("avg time (float): %.2fs\n", avg_float);

    return 0;
}

// Why they differ: total / 3 is int divided by int, so C throws away the
// decimals (59). total / 3.0f uses a float, so it keeps them (59.67).
