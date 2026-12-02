/* === Searching [Linear + Binary] === */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// === Global Variables ===
#define MAX_SIZE 50
#define RANDOM_START 100
#define RANDOM_END 999

int ARRAY[MAX_SIZE] = {0};
int ARRAY_SIZE = 0;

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

// Fill an array with n random numbers
int fill_array(int *arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = generate_random_number(RANDOM_START, RANDOM_END);
    }
    ARRAY_SIZE = n;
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

    fill_array(ARRAY, 20); // fill the array with 20 random numbers initially

    int choice = 0;
    do
    {
        printf("\n===== MENU [Searching] =====\n");
        printf("1. View Array\n");
        printf("2. Linear Search\n");
        printf("3. Binary Search\n");
        printf("4. Compare Linear and Binary Search\n");
        printf("5. Randomize Array Elements (size = 20)\n");
        printf("6. Exit\n");

        if (get_int_input("Enter your choice: ", 3, &choice))
        {
            switch (choice)
            {
            case 1:
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                printf("\nExiting...\n");
                break;
            default:
                printf("\nInvalid choice!\n");
            }
        }
    } while (choice != 6);

    return 0;
}