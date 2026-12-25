#include "as_can.h"

uint16_t as_pack(const as_inputs_t *in)
{
    uint16_t bits = 0;
    if (in->asms_on)          bits |= 1u << AS_BIT_ASMS_ON;
    if (in->ebs_armed)        bits |= 1u << AS_BIT_EBS_ARMED;
    if (in->ebs_ok)           bits |= 1u << AS_BIT_EBS_OK;
    if (in->res_emergency)    bits |= 1u << AS_BIT_RES_EMERGENCY;
    if (in->go)               bits |= 1u << AS_BIT_GO;
    if (in->mission_selected) bits |= 1u << AS_BIT_MISSION_SELECTED;
    if (in->mission_finished) bits |= 1u << AS_BIT_MISSION_FINISHED;
    if (in->standstill)       bits |= 1u << AS_BIT_STANDSTILL;
    if (in->ts_on)            bits |= 1u << AS_BIT_TS_ON;
    return bits;
}

as_inputs_t as_unpack(uint16_t bits)
{
    as_inputs_t in;
    // Shift the bit we want down to position 0, then keep only that bit
    in.asms_on          = (bits >> AS_BIT_ASMS_ON) & 1u;
    in.ebs_armed        = (bits >> AS_BIT_EBS_ARMED) & 1u;
    in.ebs_ok           = (bits >> AS_BIT_EBS_OK) & 1u;
    in.res_emergency    = (bits >> AS_BIT_RES_EMERGENCY) & 1u;
    in.go               = (bits >> AS_BIT_GO) & 1u;
    in.mission_selected = (bits >> AS_BIT_MISSION_SELECTED) & 1u;
    in.mission_finished = (bits >> AS_BIT_MISSION_FINISHED) & 1u;
    in.standstill       = (bits >> AS_BIT_STANDSTILL) & 1u;
    in.ts_on            = (bits >> AS_BIT_TS_ON) & 1u;
    return in;
}
