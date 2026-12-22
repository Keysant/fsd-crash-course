#include <stdio.h>

void swap(int *a, int *b)
{
    int temp = *a; 
    *a = *b; 
    *b = temp; 
}

void min_max(const int *arr, int n, int *mn, int *mx)
{
    *mn = arr[0];
    *mx = arr[0]; 
    for (int i = 1; i < 6; i++ )
    {
        if (arr[i] < *mn)
        {
            *mn = arr[i];
        }
        if (arr[i] > *mx)
        {
            *mx = arr[i]; 
        }
    }
}

int main (void)
{   // exercise 1
    int x = 3; 
    int y = 8; 

    printf("before x: %d, y = %d\n", x, y);
    swap(&x, &y); 
    printf("after x: %d, y = %d\n", x, y); 

    // exercise 2
    int laps[6] = {20, 19, 21, 22, 18, 17}; 
    int smallest, biggest; 
    min_max(laps, 6, &smallest, &biggest); 

    printf("min = %d, max = %d\n", smallest, biggest); 

    return 0; 

}