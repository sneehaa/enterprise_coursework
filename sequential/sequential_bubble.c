#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// firstly, 
void generate_rand_arr(int *arr, int size) { //generate randpm array
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000;
    }
}

// function for verifying if array is sorted
int arr_sorted(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return 0;
        }
    }
    return 1;
}

// sequential bubble sorting implementation
void sequential_bubble_sort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // here we swap the elements
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

double get_time_seconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1000000000.0;
}

int main() {
    int sizes[] = {1000, 2000, 5000, 10000, 20000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    printf("Sequential Bubble Sort Performance Analysis \n\n");
    printf("%-10s %-15s %-15s %-10s\n", "Size", "Time (seconds)", "Time (ms)", "Status");
    
    srand(time(NULL));
    
    for (int i = 0; i < num_sizes; i++) {
        int size = sizes[i];
        int *arr = (int *)malloc(size * sizeof(int));
        
        if (arr == NULL) {
            printf("Memory allocation failed for size %d\n", size);
            continue;
        }
        
        // generating random array
        generate_rand_arr(arr, size);
        
        // and mesauring execution time
        double start_time = get_time_seconds();
        sequential_bubble_sort(arr, size);
        double end_time = get_time_seconds();
        
        double total_time = end_time - start_time;
        double total_ms = total_time * 1000.0;
        
        // finally verify sorting
        int sorted = arr_sorted(arr, size);
        
        printf("%-10d %-15.6f %-15.2f %-10s\n", 
               size, total_time, total_ms, 
               sorted ? "Sorted" : "Failed");
        
        free(arr);
    }
    
    return 0;
}