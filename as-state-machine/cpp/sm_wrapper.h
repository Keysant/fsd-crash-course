#ifndef SM_WRAPPER_H
#define SM_WRAPPER_H

#include <stdint.h>

#define SM_BIT_ASMS_ON              0
#define SM_BIT_EBS_ARMED            1
#define SM_BIT_EBS_OK               2
#define SM_BIT_RES_EMERGENCY        3
#define SM_BIT_GO                   4
#define SM_BIT_MISSION_SELECTED     5
#define SM_BIT_MISSION_FINISHED     6
#define SM_BIT_STANDSTILL           7
#define SM_BIT_TS_ON                8

#ifdef __cplusplus
extern "C" {
#endif

void *sm_create(void);
void sm_update(void *h, uint16_t input_bits, uint32_t dt_ms);
int sm_state(void *h);
const char *sm_state_name(void *h);
void sm_destroy(void *h);

#ifdef __cplusplus
}
#endif

#endif
