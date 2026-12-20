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

    // Module 2: name every state
    // 0 = AS Off, 1 = AS Ready, 2 = AS Driving, 3 = AS Emergency, 4 = AS Finished
    int state = 0;
    printf("\nStates:\n");
    while (state <= 5)
    {
        switch (state)
        {
            case 0:
                printf("%d: AS Off\n", state);
                break;
            case 1:
                printf("%d: AS Ready\n", state);
                break;
            case 2:
                printf("%d: AS Driving\n", state);
                break;
            case 3:
                printf("%d: AS Emergency\n", state);
                break;
            case 4:
                printf("%d: AS Finished\n", state);
                break;
            default:
                printf("%d: Unknown state\n", state);
        }
        state++;
    }

    return 0;
}
