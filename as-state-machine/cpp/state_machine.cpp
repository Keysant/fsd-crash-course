#include "state_machine.hpp"

static AsState next_state(AsState s, const Inputs& in, uint32_t ms_in_state)
{
    if (s == AsState::Ready || s == AsState::Driving || s == AsState::Finished)
    {
        if (in.res_emergency || !in.ebs_ok)
        {
            return AsState::Emergency; 
        }
    }


switch (s)
    {
        case AsState::Off:
            if (in.asms_on && in.ebs_armed && in.ebs_ok && in.ts_on && in.mission_selected)
            {
                return AsState::Ready;
            }
            break;
        case AsState::Ready:
            if (!in.asms_on)
            {
                return AsState::Off;
            }
            // 5 s rule: GO only counts after 5 s in AS Ready
            if (in.go && ms_in_state >= 5000)
            {
                return AsState::Driving;
            }
            break;
        case AsState::Driving:
            if (in.mission_finished && in.standstill)
            {
                return AsState::Finished;
            }
            break;
        case AsState::Finished:
            if (!in.asms_on)
            {
                return AsState::Off;
            }
            break;
        case AsState::Emergency:
            if (!in.asms_on && in.standstill)
            {
                return AsState::Off;
            }
            break;
    }
    return s;
}

void StateMachine::update(const Inputs& in, uint32_t dt_ms)
{
    ms_in_state_ += dt_ms;
    AsState next = next_state(state_, in, ms_in_state_);
    if (next != state_)
    {
        state_ = next;
        ms_in_state_ = 0; // new state, restart the clock
    }
}

AsState StateMachine::state() const
{
    return state_;
}

const char* to_string(AsState s)
{
    switch (s)
    {
        case AsState::Off:       return "AS Off";
        case AsState::Ready:     return "AS Ready";
        case AsState::Driving:   return "AS Driving";
        case AsState::Emergency: return "AS Emergency";
        case AsState::Finished:  return "AS Finished";
    }
    return "Unknown";
}
