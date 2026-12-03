/* === Searching [Linear + Binary] === */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// === Global Variables ===
#define MAX_SIZE 50
#define RANDOM_START 100
#define RANDOM_END 999
#define SEARCH_TIMING_ITERATIONS 100000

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
void fill_array(int *arr, int n)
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

// Sorting [Quick Sort is used here] (used by Binary Search)
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

int count_digits(int n)
{
    int count = 0;

    do
    {
        count++;
        n /= 10;
    } while (n != 0);

    return count;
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

int measure_search(int (*search_function)(int *, int, int), int *arr, int n, int key, int *index, double *seconds)
{
    // this function was made using an AI agent, manually verified.
    clock_t start = clock();
    if (start == (clock_t)-1)
    {
        return 0;
    }

    volatile int search_key = key;
    for (int i = 0; i < SEARCH_TIMING_ITERATIONS; i++)
    {
        *index = search_function(arr, n, search_key);
    }

    clock_t end = clock();
    if (end == (clock_t)-1 || end < start)
    {
        return 0;
    }

    *seconds = (double)(end - start) / CLOCKS_PER_SEC;
    return 1;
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

void searchElement(short int type)
{
    if (ARRAY_SIZE == 0)
    {
        printf("\nArray is Empty!\n");
        return;
    }
    printf("\n");
    int value;
    if (!get_int_input("Enter a value to search: ", 3, &value))
    {
        return;
    }

    if (type == 0)
    {
        // Linear Search
        printf("\nLinear Search [value = %d]:", value);

        int index;
        double seconds;
        if (!measure_search(linearSearch, ARRAY, ARRAY_SIZE, value, &index, &seconds))
        {
            printf("\nUnable to read CPU time.\n");
            return;
        }

        if (index < 0)
        {
            printf("\n(Value not found in Array!)\n");
        }
        else
        {
            printf("\nValue found at array index: %d\n\n", index);
            print_array_elements(ARRAY, ARRAY_SIZE);
        }
        printf("\n[CPU time for %d searches: %.6f seconds]\n", SEARCH_TIMING_ITERATIONS, seconds);
    }
    else if (type == 1)
    {
        // Binary Search
        printf("\nBinary Search [value = %d]:", value);

        int *duplicate_array = copy_array(ARRAY, ARRAY_SIZE);
        if (duplicate_array == NULL)
        {
            printf("\nFailed to allocate enough memory to copy original array!\n");
            return;
        }

        quickSort(duplicate_array, 0, ARRAY_SIZE - 1);
        int index;
        double seconds;
        if (!measure_search(binarySearch, duplicate_array, ARRAY_SIZE, value, &index, &seconds))
        {
            printf("\nUnable to read CPU time.\n");
            free(duplicate_array);
            return;
        }

        if (index < 0)
        {
            printf("\n(Value not found in Array!)\n");
        }
        else
        {
            printf("\nValue found at array index: %d\n\n", index);
            print_array_elements(duplicate_array, ARRAY_SIZE);
            for (int i = 0; i < index; i++)
            {
                int digits_count = count_digits(duplicate_array[i]) + 3; // +3 for space & [, ]
                for (int j = 0; j < digits_count; j++)
                {
                    printf(" ");
                }
            }
            printf("^\n");
        }
        printf("\n[CPU time for %d searches: %.6f seconds]\n", SEARCH_TIMING_ITERATIONS, seconds);

        free(duplicate_array);
    }
}

void compareSearches(void)
{
    if (ARRAY_SIZE == 0)
    {
        printf("\nArray is Empty!\n");
        return;
    }

    int value;
    printf("\n");
    if (!get_int_input("Enter a value to compare: ", 3, &value))
    {
        return;
    }

    int *duplicate_array = copy_array(ARRAY, ARRAY_SIZE);
    if (duplicate_array == NULL)
    {
        printf("\nFailed to allocate enough memory to copy original array!\n");
        return;
    }
    quickSort(duplicate_array, 0, ARRAY_SIZE - 1);

    int linear_index;
    int binary_index;
    double linear_seconds;
    double binary_seconds;
    if (!measure_search(linearSearch, ARRAY, ARRAY_SIZE, value, &linear_index, &linear_seconds) ||
        !measure_search(binarySearch, duplicate_array, ARRAY_SIZE, value, &binary_index, &binary_seconds))
    {
        printf("\nUnable to read CPU time.\n");
        free(duplicate_array);
        return;
    }

    printf("\nSearch comparison for value %d (%d searches each; sorting excluded):\n", value, SEARCH_TIMING_ITERATIONS);
    printf("Linear Search: %s [CPU time: %.6f seconds]\n",
           linear_index < 0 ? "not found" : "found", linear_seconds);
    printf("Binary Search: %s [CPU time: %.6f seconds]\n",
           binary_index < 0 ? "not found" : "found", binary_seconds);

    if (linear_seconds < binary_seconds)
    {
        printf("Linear Search was faster in this run.\n");
    }
    else if (binary_seconds < linear_seconds)
    {
        printf("Binary Search was faster in this run.\n");
    }
    else
    {
        printf("Both searches took the same measured CPU time.\n");
    }

    free(duplicate_array);
}

int main(void)
{
    srand((unsigned)time(NULL)); // seed the generator for random number generation

    fill_array(ARRAY, 25); // fill the array with 25 random numbers initially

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
        printf("7. Randomize Array Elements (size = 25)\n");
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
                searchElement(0);
                break;
            case 5:
                searchElement(1);
                break;
            case 6:
                compareSearches();
                break;
            case 7:
                fill_array(ARRAY, 25);
                printf("\nRandomized elements in array. [new size = %d]\n", ARRAY_SIZE);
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