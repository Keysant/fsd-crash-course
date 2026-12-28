#include <stdio.h>
#include "counter.h"

int main(void) {
    void *h = counter_create();             
    counter_inc(h);
    counter_inc(h);                                                  
    printf("%d\n", counter_value(h));      
    return 0;
}