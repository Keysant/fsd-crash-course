#include <stdio.h>

int main(void)
{
    int x = 1;
    printf("before the block: x = %d\n", x);

    if (1)
    {
        int x = 2;
        printf("inside the block: x = %d\n", x);
    }

    printf("after the block:  x = %d\n", x);
    return 0;
}
/* The x inside { } is a brand-new variable that only lives inside the block.
   It hides the outer x for a moment, but never changes it.
   When the block ends, the inner x is gone, so we see the outer x = 1 again. */
