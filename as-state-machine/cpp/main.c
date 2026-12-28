#include <stdio.h>
#include <stdint.h>
#include "sm_wrapper.h"

// A plain C program that drives the C++ state machine through sm_wrapper.h.
// This is what the STM32 firmware will do.

#define READY_BITS ((1u << SM_BIT_ASMS_ON) | (1u << SM_BIT_EBS_ARMED) | (1u << SM_BIT_EBS_OK) \
                    | (1u << SM_BIT_TS_ON) | (1u << SM_BIT_MISSION_SELECTED))

int main(void)
{
    // The scripted run: each phase holds some input bits for some milliseconds
    uint16_t phase_bits[5] = {
        0,                                                      // car parked, ASMS off
        READY_BITS,                                             // ASMS on, everything OK
        READY_BITS | (1u << SM_BIT_GO),                         // GO pressed
        READY_BITS | (1u << SM_BIT_GO) | (1u << SM_BIT_RES_EMERGENCY), // RES pressed
        (1u << SM_BIT_EBS_ARMED) | (1u << SM_BIT_STANDSTILL)    // car stopped, ASMS off
    };
    int phase_ms[5] = {500, 1000, 6000, 500, 500};

    void *sm = sm_create();
    int t_ms = 0;
    int last = sm_state(sm);
    printf("t=%5d ms: start in %s\n", t_ms, sm_state_name(sm));

    for (int p = 0; p < 5; p++)
    {
        for (int i = 0; i < phase_ms[p] / 10; i++)
        {
            sm_update(sm, phase_bits[p], 10);
            t_ms += 10;
            if (sm_state(sm) != last)
            {
                printf("t=%5d ms: inputs 0x%04X -> %s\n", t_ms, phase_bits[p], sm_state_name(sm));
                last = sm_state(sm);
            }
        }
    }

    printf("t=%5d ms: end in %s (state number %d)\n", t_ms, sm_state_name(sm), sm_state(sm));
    sm_destroy(sm);
    return 0;
}
