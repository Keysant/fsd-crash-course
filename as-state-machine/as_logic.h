#ifndef AS_LOGIC_H
#define AS_LOGIC_H

void as_step(int *state, int asms_on, int ebs_ok, int res_ok);

void as_replay(const int *asms, const int *ebs, const int *res, int n, int *state);

#endif 