#include <stdio.h>

float kmh_to_ms(float kmh)
{
    return kmh / 3.6f; 
}
int main (void)
{
    float speed = 36.0;
    printf("%.1f km/h = %.1f m/s\n", speed, kmh_to_ms(speed));
}