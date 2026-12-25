#ifndef AS_CAN_H
#define AS_CAN_H

#include <stdint.h>
#include "as_logic.h"

// Bit position of each input inside the 16-bit CAN value
#define AS_BIT_ASMS_ON          0
#define AS_BIT_EBS_ARMED        1
#define AS_BIT_EBS_OK           2
#define AS_BIT_RES_EMERGENCY    3
#define AS_BIT_GO               4
#define AS_BIT_MISSION_SELECTED 5
#define AS_BIT_MISSION_FINISHED 6
#define AS_BIT_STANDSTILL       7
#define AS_BIT_TS_ON            8

uint16_t as_pack(const as_inputs_t *in);

as_inputs_t as_unpack(uint16_t bits);

#endif
