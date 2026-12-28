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

as_state_t as_next(as_state_t s, const as_inputs_t *in, uint32_t ms_in_state)
{
    if (s == AS_READY || s == AS_DRIVING || s == AS_FINISHED)
    {
        if (in->res_emergency || !in->ebs_ok)
        {
            return AS_EMERGENCY; 
        }
    }

    switch (s)
    {
        case AS_OFF:
            if (in->asms_on && in->ebs_armed && in->ebs_ok && in->ts_on && in->mission_selected)
            {
                return AS_READY; 
            }
            break; 
        case AS_READY:
            if (!in->asms_on)
            {
                return AS_OFF;
            }
            // 5 s rule: GO only counts after 5 s in AS Ready
            if (in->go && ms_in_state >= 5000)
            {
                return AS_DRIVING;
            }
            break;
        case AS_DRIVING:
            if(in->mission_finished && in->standstill)
            {
                return AS_FINISHED; 
            }
            break; 
        case AS_FINISHED:
            if (!in->asms_on)
            {
                return AS_OFF; 
            }
            break; 
        case AS_EMERGENCY:
            if (!in->asms_on && in->standstill)
            {
                return AS_OFF;
            }
            break; 
    }  
    
    return s; 
}
