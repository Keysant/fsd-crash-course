#include <stdio.h>
#include "module-03clamp.h"

int main (void)
{
    int duty = clamp(42, 0, 100);
    printf("%d\n", duty);
    return 0;
}