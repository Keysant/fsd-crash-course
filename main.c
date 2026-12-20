#include <stdio.h> 

int main()
{
    // Module 0: hello world
    printf("Hello From C!\n"); // \n means new line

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

    // AS state machine v0.1
    int asms_on = 0;
    int ebs_armed = 1;
    int res_ok = 1;
    float as_speed_kmh = 0.0f;
    printf("AS state machine v0.1\n");
    printf("asms_on: %d\n", asms_on);
    printf("ebs_armed: %d\n", ebs_armed);
    printf("res_ok: %d\n", res_ok);
    printf("speed_kmh: %.1f\n", as_speed_kmh);

    return 0; 
}