#ifndef STATE_MACHINE_HPP
#define STATE_MACHINE_HPP

#include <cstdint>

enum class AsState { Off, Ready, Driving, Emergency, Finished };

struct Inputs
{
    bool asms_on;
    bool ebs_armed;
    bool ebs_ok;
    bool res_emergency;
    bool go;
    bool mission_selected;
    bool mission_finished;
    bool standstill;
    bool ts_on;
};

class StateMachine
{
public:
    void update(const Inputs& in, uint32_t dt_ms);
    AsState state() const;

private:
    AsState state_ = AsState::Off;
    uint32_t ms_in_state_ = 0;
};

const char* to_string(AsState s);

#endif
