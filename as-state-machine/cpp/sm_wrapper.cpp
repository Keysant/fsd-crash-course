#include "sm_wrapper.h"
#include "state_machine.hpp"

// Reads one bit out of the packed inputs
static bool bit(uint16_t bits, int pos)
{
    return ((bits >> pos) & 1u) != 0;
}

void *sm_create(void)
{
    return new StateMachine();
}

void sm_update(void *h, uint16_t input_bits, uint32_t dt_ms)
{
    StateMachine *sm = static_cast<StateMachine *>(h);

    Inputs in{};
    in.asms_on          = bit(input_bits, SM_BIT_ASMS_ON);
    in.ebs_armed        = bit(input_bits, SM_BIT_EBS_ARMED);
    in.ebs_ok           = bit(input_bits, SM_BIT_EBS_OK);
    in.res_emergency    = bit(input_bits, SM_BIT_RES_EMERGENCY);
    in.go               = bit(input_bits, SM_BIT_GO);
    in.mission_selected = bit(input_bits, SM_BIT_MISSION_SELECTED);
    in.mission_finished = bit(input_bits, SM_BIT_MISSION_FINISHED);
    in.standstill       = bit(input_bits, SM_BIT_STANDSTILL);
    in.ts_on            = bit(input_bits, SM_BIT_TS_ON);

    sm->update(in, dt_ms);
}

int sm_state(void *h)
{
    StateMachine *sm = static_cast<StateMachine *>(h);
    return static_cast<int>(sm->state());
}

const char *sm_state_name(void *h)
{
    StateMachine *sm = static_cast<StateMachine *>(h);
    return to_string(sm->state());
}

void sm_destroy(void *h)
{
    delete static_cast<StateMachine *>(h);
}
