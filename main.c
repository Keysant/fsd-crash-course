#include <stdio.h>
#include <string.h>
#include "as_names.h"

#define LOG_LEN 8
#define N_MISSIONS 6

void as_step(int *state, int asms_on, int ebs_ok, int res_ok)
{
    if (!res_ok || !ebs_ok)
    {
        *state = 3; // AS Emergency, from any state
    }
    else if (*state == 0 && asms_on)
    {
        *state = 1; // AS off so AS ready
    }
    else if (*state == 1 && !asms_on)
    {
        *state = 0; // AS ready so AS Off
    }
    else if (*state == 3 && !asms_on)
    {
        *state = 0; // AS emergency so AS Off
    }
    // anything else stay in the same state
}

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

    int asms_log[LOG_LEN] = {0, 0, 1, 1, 1, 1, 0, 0};
    int ebs_log[LOG_LEN] = {1, 1, 1, 1, 1, 1, 1, 1};
    int res_log[LOG_LEN] = {1, 1, 1, 1, 0, 1, 1, 1};
    // This is sort of a story I made, e.g t = 0,1: autonomous swtich off, t = 2-5: switch is on
    // res (remote emergency stop) 1 = OK, 0 = pressed (emergency)
    // at t = 4 res is pressed so t = 6, 7 the asms is turned off 

    // Missions the car knows
    const char *missions[N_MISSIONS] = 
    {
        "acceleration", "skidpad", "autocross", 
        "trackdrive", "ebs_test", "inspection"
    }; 

    printf("\nInput log:\n");
    printf("t asms ebs res\n");
    for (int t = 0; t < LOG_LEN; t++)
    {
        printf("%d %4d %3d %3d\n", t, asms_log[t], ebs_log[t], res_log[t]);
    }

    const char *chosen = "trackdrive"; 
    
    int mission_index = -1; // -1 means not found yet
    for (int i = 0; i < N_MISSIONS; i++)
    {
        if (strcmp(chosen, missions[i]) == 0)
        {
            mission_index = i; 
            break;
        }
    }
    
    printf("\n"); 
    if (mission_index >= 0)
    {
        printf("Mission: %s (number %d)\n", missions[mission_index], mission_index); 
    }
    else 
    {
        printf("Unknown mission: %s\n", chosen); 
    }

    state = 0; 
    printf("\nRun:\n");
    for (int t = 0; t < LOG_LEN; t++)
    {
        as_step(&state, asms_log[t], ebs_log[t], res_log[t]);
        printf("t=%d: %s\n", t, as_state_name(state)); 
    }

    return 0;
}
