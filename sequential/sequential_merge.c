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

// merging 2 subarrays
void merge(int *arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    // creating temp arrays
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));
    
    // copying data to temp arrays
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    // merging temporary array back into the array
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
    
    free(L);
    free(R);
}

// sequential merge sort
void sequential_merge_sort(int *arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        // sorting 1st & 2nd halves
        sequential_merge_sort(arr, left, mid);
        sequential_merge_sort(arr, mid + 1, right);
        
        //merging the sorted values
        merge(arr, left, mid, right);
    }
}

// time in seconds for accuracy
double get_time_seconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1000000000.0;
}

int main() {
    // testing with diff arr sizes
    int sizes[] = {10000, 50000, 100000, 200000, 500000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    printf(" Sequential Merge Sort Performance Analysis \n");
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
        
        // mesaruting exec time
        double start_time = get_time_seconds();
        sequential_merge_sort(arr, 0, size - 1);
        double end_time = get_time_seconds();
        
        double total_time = end_time - start_time;
        double total_ms = total_time * 1000.0;
        
        // verify sorting
        int sorted = arr_sorted(arr, size);
        
        printf("%-10d %-15.6f %-15.2f %-10s\n", 
               size, total_time, total_ms, 
               sorted ? "Sorted" : "Failed");
        
        free(arr);
    }

    
    return 0;
} 