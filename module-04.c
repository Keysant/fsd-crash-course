#include <stdio.h>
#include <string.h>

int main(void) {
    int speeds[4] = {12, 15, 9, 20,};
    int total = 0;
    for (int i = 0; i < 4; i++) {
        total += speeds[i];
    }
    printf("avg %d\n", total / 4);


    // Finding best lap speed in 6 laps
    int lap_speeds[6] = {20, 19, 21, 22, 18, 17}; 
    int best = lap_speeds[0];
    for (int i = 1; i < 6; i++)
    {
        if (lap_speeds[i] < best)
        {
            best = lap_speeds[i];
        } 
    }
    printf("%d\n", best); 

    const char*mission_name = "HowLongAmI";
    int length = strlen(mission_name); 
    printf("%d letters in mission_name\n", length);  
    return 0;
}