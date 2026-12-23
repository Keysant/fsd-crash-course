#include <stdio.h>


float average (const float *v, int n)
{
    float total = 0; 
    for (int i = 0; i < 4; i++)
    {
        total += v[i]; 
    }
    return total / n;
}

void show_size(const int *a)
{
    printf("in function: %zu\n", sizeof(a)); 
}

int main (void)
{
    // Exercise 1
    int laps[4] = {20, 19, 21, 22}; 
    int *p = laps;
    
    for (int i = 0; i < 4; i++)
    {
        printf("%d\n", *p); 
        p++; 
    }

    // exercise 2
    float speeds[4] = {10.1, 10.3, 9.9, 10.0};
    float avg = average(speeds, 4);
    printf("average = %.3f\n", avg);

    // exercise 3
    int arr[6] = {1, 2, 3, 4, 5, 6}; 
    printf("size of the array %zu", sizeof(arr)); 
    show_size(arr); 
    

    return 0; 
}