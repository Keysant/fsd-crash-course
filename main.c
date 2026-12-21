#include <stdio.h>
#include "as_names.h"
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
    for (state =0; state <= 5; state++)
    {
        printf("%d = %s\n", state, as_state_name(state)); 
    }


    return 0;
}
