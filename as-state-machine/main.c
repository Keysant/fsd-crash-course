#define _DEFAULT_SOURCE

#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include "as_names.h"
#include "as_logic.h"
#include "as_can.h"

#define LOG_LEN 8
#define N_MISSIONS 6
#define RUN_LEN 11

volatile sig_atomic_t g_res_pressed = 0;
void on_sigint(int sig)
{
    (void)sig;
    g_res_pressed = 1; 
}

int inputs_equal(const as_inputs_t *a, const as_inputs_t *b)
{
    return a->asms_on == b->asms_on &&
           a->ebs_armed == b->ebs_armed &&
           a->ebs_ok == b->ebs_ok &&
           a->res_emergency == b->res_emergency &&
           a->go == b->go &&
           a->mission_selected == b->mission_selected &&
           a->mission_finished == b->mission_finished &&
           a->standstill == b->standstill &&
           a->ts_on == b->ts_on;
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
    for (state = 0; state <= 5; state++)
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
    printf("\nReplay:\n");
    as_replay(asms_log, ebs_log, res_log, LOG_LEN, &state); 
    printf("Final state: %s\n", as_state_name(state));  

    as_inputs_t run[RUN_LEN] = {
        {.ebs_armed = 1, .ebs_ok = 1},                                                   // t=0 parked
        {.asms_on = 1, .ebs_armed = 1, .ebs_ok = 1, .ts_on = 1, .mission_selected = 1},  // t=1 ready
        {.asms_on = 1, .ebs_armed = 1, .ebs_ok = 1, .ts_on = 1, .mission_selected = 1},  // t=2 waiting
        {.asms_on = 1, .ebs_armed = 1, .ebs_ok = 1, .ts_on = 1, .mission_selected = 1,
         .go = 1},                                                                       // t=3 GO
        {.asms_on = 1, .ebs_armed = 1, .ebs_ok = 1, .ts_on = 1, .mission_selected = 1},  // t=4 driving
        {.asms_on = 1, .ebs_armed = 1, .ebs_ok = 1, .ts_on = 1, .mission_selected = 1,
         .mission_finished = 1},                                                         // t=5 done, rolling
        {.asms_on = 1, .ebs_armed = 1, .ebs_ok = 1, .ts_on = 1, .mission_selected = 1,
         .mission_finished = 1, .standstill = 1},                                        // t=6 stopped
        {.ebs_armed = 1, .ebs_ok = 1, .standstill = 1},                                  // t=7 ASMS off
        {.asms_on = 1, .ebs_armed = 1, .ebs_ok = 1, .ts_on = 1, .mission_selected = 1,
         .standstill = 1},                                                               // t=8 ready again
        {.asms_on = 1, .ebs_armed = 1, .ebs_ok = 1, .ts_on = 1, .mission_selected = 1,
         .standstill = 1, .res_emergency = 1},                                           // t=9 RES pressed
        {.ebs_armed = 1, .ebs_ok = 1, .standstill = 1, .res_emergency = 1},              // t=10 ASMS off
    };

    // How long each row lasts. Row 2 waits 5 s in AS Ready, so GO at t=3 is allowed (5 s rule)
    uint32_t row_ms[RUN_LEN] = {100, 100, 5000, 100, 100, 100, 100, 100, 100, 100, 100};

    as_state_t cur = AS_OFF;
    uint32_t ms_in_state = 0;
    printf("\nFull run (as_next):\n");
    for (int t = 0; t < RUN_LEN; t++)
    {
        ms_in_state += row_ms[t];   // time passes before we look at the row
        as_state_t next = as_next(cur, &run[t], ms_in_state);
        if (next != cur)
        {
            printf("t=%d: %s -> %s\n", t, as_state_name(cur), as_state_name(next));
            cur = next;
            ms_in_state = 0;   // new state: restart its clock
        }
    }
    printf("Final state: %s\n", as_state_name(cur));

    printf("\nCAN self-test:\n");
    for (int t = 0; t < RUN_LEN; t++)
    {
        uint16_t bits = as_pack(&run[t]);
        as_inputs_t back = as_unpack(bits);
        if (inputs_equal(&run[t], &back))
        {
            printf("  row %2d: 0x%04X  round trip OK\n", t, bits);
        }
        else
        {
            printf("  row %2d: 0x%04X  round trip FAILED\n", t, bits);
        }
    }

    // Every input on: the 9 lowest bits are all 1
    as_inputs_t all_on = {1, 1, 1, 1, 1, 1, 1, 1, 1};
    printf("  all on: 0x%04X\n", as_pack(&all_on));

    signal(SIGINT, on_sigint);
    printf("\nLive mode: Running every 10ms. Press Ctrl + C to press the RES.\n");

    as_inputs_t live = {.asms_on = 1, .ebs_armed = 1, .ebs_ok = 1, .ts_on = 1, .mission_selected = 1}; 
    as_state_t live_state = AS_OFF;
    uint32_t live_ms = 0;
    uint32_t live_in_state = 0; 

    while (live_state != AS_EMERGENCY)
    {
        live.go = (live_ms >= 1000);
        if (g_res_pressed)
        {
            live.res_emergency = 1;
        }

        as_state_t next = as_next(live_state, &live, live_in_state);
        if (next != live_state)
        {
            printf("[%5u ms] %s -> %s \n", live_ms, as_state_name(live_state),
                   as_state_name(next));
            live_state = next;
            live_in_state = 0;
        }
        else if (live_ms % 1000 == 0)
        {
            printf("[%5u ms] %s\n", live_ms, as_state_name(live_state));   // heartbeat
        }

        usleep(10000);   // sleep = 10 ms
        live_ms += 10;
        live_in_state += 10;
    }
    printf("RES pressed. Final state: %s\n", as_state_name(live_state));

    return 0;
}
