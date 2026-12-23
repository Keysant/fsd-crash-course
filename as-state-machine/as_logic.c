#include <stdio.h>
#include "as_logic.h"
#include "as_names.h"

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
        *state = 0; // AS ready to AS Off
    }
    else if (*state == 3 && !asms_on)
    {
        *state = 0; // AS emergency so AS Off
    }
    // anything else stay in the same state
}

void as_replay(const int *asms, const int *ebs, const int *res, int n, int *state)
{
    for(int t = 0; t < n; t++)
    {
        int before = *state; 
        as_step(state, *(asms + t), *(ebs + t), *(res +t)); 
        if (*state != before)
        {
            printf("t=%d: %s ---> %s\n", t, as_state_name(before), as_state_name(*state)); 
        }
    }
}
