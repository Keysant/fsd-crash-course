#include <stdio.h>

int main()
{
    // Module 1: hello team
    printf("Hello\n");
    printf("Ankit Kumar, Formula SAE Driverless\n");

    // Module 1: car status
    int speed_kmh = 60;
    float steering_angle = -12.5;
    char gear = 'D';
    printf("Speed: %dkm/h\n", speed_kmh);
    printf("Steering angle: %.1f\n", steering_angle);
    printf("gear: %c\n", gear);

    // Module 1: average lap time
    int total = 61 + 58 + 60;
    float avg = total / 3.0f;
    printf("avg time: %.1fs\n", avg);

    return 0;
}
