#include <stdio.h>

int main()
{
    // AS state machine v0.1
    int asms_on = 0;
    int ebs_armed = 1;
    int res_ok = 1;
    float speed_kmh = 0.0f;
    printf("AS state machine v0.1\n");
    printf("asms_on:   %d\n", asms_on);
    printf("ebs_armed: %d\n", ebs_armed);
    printf("res_ok:    %d\n", res_ok);
    printf("speed_kmh: %.1f\n", speed_kmh);
    
    int state = 0; 
    // 0 = Off, 1 = ready, 2 = Driving, 3 = Emergency, 4 = Finished 
    printf("\nAll States\n");
    for (state = 0; state <= 5; state++)
    {
        printf("%d = ", state);
        switch (state)
        {
            case 0: 
            printf("AS OFF\n");
            break;
            case 1: 
            printf("AS Ready\n");
            break;
            case 2: 
            printf("AS Driving\n");
            break; 
            case 3: 
            printf("AS Emergency\n");
            break;
            case 4: 
            printf("AS Finished\n");
            break;
            default: 
            printf("Unknown\n");
            break;

        }

    }


    return 0;
}
