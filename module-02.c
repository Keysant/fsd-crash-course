#include <stdio.h>

int main()
{
    // Module 2: gear
    char gear = 'D';
    switch (gear)
    {
        case 'D':
            printf("You are in Drive\n");
            break;
        case 'P':
            printf("You are in Park\n"); 
            break; 
        case 'R': 
            printf("You are in Reverse\n");
            break; 
        case 'N':
            printf("You are in Neutral\n"); 
            break;
        default:
            printf("Unknown gear\n");


    }

    // Module 2: countdown
    int i = 5;
    while (i > 0) 
    {  
        printf("%d\n", i);
        i--;
    }

    printf("Time from 5 to 1 complete\n");

    // Module 2: speedwarn
    int speed = 0; 
    
    while (speed <= 120) {
          if (speed < 80)
        {
        printf("%d km/h: OK\n", speed);
        }
        else if (speed <= 100)
        {
        printf("%d km/h: Fast\n", speed);
        }
        else 
        {
        printf("%d km/h: Limit\n", speed);
        }
        speed = speed + 20; 
    }

    
    return 0;
}
