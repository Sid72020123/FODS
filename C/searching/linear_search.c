#include <stdio.h>

int linearSearch(int *arr, int n, int key)
{
    for (int i = 0; i < n; i++)
    {
        if (arr[i] == key)
            return i;
    }
    return -1;
}

int main(void)
{
    int arr[] = {1, 2, 3, 4, 5};
    printf("\nSearch Result: %d\n", linearSearch(arr, 5, 6));
    printf("\nSearch Result: %d\n", linearSearch(arr, 5, 3));
    printf("\nSearch Result: %d\n", linearSearch(arr, 5, 1));
    printf("\nSearch Result: %d\n", linearSearch(arr, 5, 5));
}