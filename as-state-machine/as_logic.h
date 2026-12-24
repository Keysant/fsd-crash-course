#ifndef AS_LOGIC_H
#define AS_LOGIC_H

#include <stdint.h>

typedef enum { AS_OFF, AS_READY, AS_DRIVING, AS_EMERGENCY, AS_FINISHED, } as_state_t;

// Everything that state machine looks at, 1 = true, 0 = false
typedef struct 
{
    int asms_on; // ASMS (master switch) is on
    int ebs_armed; // emergency brake system is armed 
    int ebs_ok; // EBS self-check has passed
    int res_emergency; // remote emergency stop, pressed
    int go; // GO signal from the RES
    int mission_selected; // a mission has been chosen
    int mission_finished; // the mission is done
    int standstill; // the car isn't moving
    int ts_on; // tractive system is on
} as_inputs_t; 

void as_step(int *state, int asms_on, int ebs_ok, int res_ok);
void as_replay(const int *asms, const int *ebs, const int *res, int n, int *state);

// work out the next state from the current state and inputs
as_state_t as_next(as_state_t s, const as_inputs_t *in, uint32_t ms_in_state); 

#endif 