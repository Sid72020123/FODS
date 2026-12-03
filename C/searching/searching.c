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

// Copy the elements of an array into new array
int *copy_array(int *arr, int n)
{
    int *new_arr = (int *)malloc(sizeof(int) * n);

    if (new_arr == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < n; i++)
    {
        new_arr[i] = arr[i];
    }

    return new_arr;
}

void print_array_elements(int *arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("[%d] ", arr[i]);
    }
    printf("\n");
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

// === CRUD Methods ===

void addElement()
{
    if (ARRAY_SIZE >= MAX_SIZE)
    {
        printf("\nArray is Full [size = %d]\n", ARRAY_SIZE);
        return;
    }

    int value;
    printf("\n{Add new element [size of array = %d]}\n", ARRAY_SIZE);

    if (!get_int_input("Enter a value: ", 3, &value))
    {
        return;
    }

    ARRAY[ARRAY_SIZE++] = value;

    printf("\nAdded '%d' to array.\n", value);
}

void deleteElement()
{
    if (ARRAY_SIZE == 0)
    {
        printf("\nArray is Empty!\n");
        return;
    }

    int value;
    printf("\n{Delete an element [size of array = %d]}\n", ARRAY_SIZE);

    if (!get_int_input("Enter a value to delete: ", 3, &value))
    {
        return;
    }

    int delete_index = linearSearch(ARRAY, ARRAY_SIZE, value);
    if (delete_index < 0)
    {
        printf("\nValue '%d' not found in array.\n", value);
    }
    else
    {
        ARRAY[delete_index] = ARRAY[ARRAY_SIZE - 1];
        ARRAY_SIZE--;
        printf("\nDeleted '%d' from array.\n", value);
    }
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
        printf("2. Add Element\n");
        printf("3. Delete Element\n");
        printf("4. Linear Search\n");
        printf("5. Binary Search\n");
        printf("6. Compare Linear and Binary Search\n");
        printf("7. Randomize Array Elements (size = 20)\n");
        printf("8. Exit\n");

        if (get_int_input("Enter your choice: ", 3, &choice))
        {
            switch (choice)
            {
            case 1:
                printf("\nArray [size = %d]:\n", ARRAY_SIZE);
                print_array_elements(ARRAY, ARRAY_SIZE);
                break;
            case 2:
                addElement();
                break;
            case 3:
                deleteElement();
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                break;
            case 7:
                break;
            case 8:
                printf("\nExiting...\n");
                break;
            default:
                printf("\nInvalid choice!\n");
            }
        }
    } while (choice != 8);

    return 0;
}