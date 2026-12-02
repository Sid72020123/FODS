/* === Searching [Linear + Binary] === */

#include <stdio.h>
#include <stdlib.h>

// === Global Variables ===
#define MAX_SIZE 50

int ARRAY[MAX_SIZE] = {0};

// === Utilities ===
int get_int_input(const char *prompt, int max_tries, int *result)
{
    int input;
    char extra;
    char buffer[100];
    int tries = 0;

    while (tries < max_tries)
    {
        printf("%s", prompt);
        fgets(buffer, sizeof(buffer), stdin);

        if (sscanf(buffer, "%d %c", &input, &extra) == 1)
        {
            *result = input;
            return 1; // SUCCESS
        }

        printf("Invalid input. Try again.\n");
        tries++;
    }

    printf("Maximum tries exceeded! Please try again...\n");
    return 0; // FAILURE
}

int generate_random_number(int range_start, int range_end)
{
    // https://www.geeksforgeeks.org/c/c-rand-function/

    return range_start + rand() % (range_end - range_start + 1);
}

// === Searching Techniques ===

// Linear Search
int linearSearch(int *arr, int n, int key)
{
    for (int i = 0; i < n; i++)
    {
        if (arr[i] == key)
            return i;
    }
    return -1;
}

// Binary Search
int binarySearch(int *arr, int n, int key)
{
    int low = 0;
    int high = n - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] == key)
        {
            return mid;
        }
        else if (arr[mid] < key)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return -1;
}

int main(void)
{
    srand((unsigned)time(NULL)); // seed the generator for random number generation

    return 0;
}