#ifndef COUNTER_H
#define COUNTER_H

#ifdef __cplusplus
extern "C" {
#endif 

void *counter_create(void); 
void counter_inc(void *h); 
int counter_value (void *h); 

#ifdef __cplusplus
}
#endif 

#endif 