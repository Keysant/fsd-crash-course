#include <stdio.h> 

int main()
{
    // Module 0: hello world
    printf("Hello From C!\n"); // \n means new line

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