#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_THREADS 8
#define THRESHOLD 10000  // to sequential below this size
#define NUM_TRIALS 5



//for calcukating the median of the program
int compare(const void*a, const void*b) {
    double diff = *(double*)a - *(double*)b;
    if (diff < 0) return -1;
    if (diff > 0) return 1;
    return 0;
}

// for passing data to threads
typedef struct {
    int *arr;
    int left;
    int right;
    int depth;
} ThreadData;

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

// thread function used for parallel merge
void *parallel_merge_sort_thread(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int *arr = data->arr;
    int left = data->left;
    int right = data->right;
    int depth = data->depth;
    
    if (left < right) {
        int mid = left + (right - left) / 2;
        int size = right - left + 1;
        
        // using sequential sorting for small araays
        if (size < THRESHOLD || depth >= 3) {
            sequential_merge_sort(arr, left, right);
        } else {
            pthread_t left_thread, right_thread;
            ThreadData left_data, right_data;
            
            // preparing data forleft half
            left_data.arr = arr;
            left_data.left = left;
            left_data.right = mid;
            left_data.depth = depth + 1;
            
            // reparing data for right half
            right_data.arr = arr;
            right_data.left = mid + 1;
            right_data.right = right;
            right_data.depth = depth + 1;
            
            // creating thread fo rboth halves
            pthread_create(&left_thread, NULL, parallel_merge_sort_thread, &left_data);
            pthread_create(&right_thread, NULL, parallel_merge_sort_thread, &right_data);
            
            // waiting fo rboth threads tofinish
            pthread_join(left_thread, NULL);
            pthread_join(right_thread, NULL);
            
            //merging sortedvalues
            merge(arr, left, mid, right);
        }
    }
    
    return NULL;
}

// main sorting function
void parallel_merge_sort(int *arr, int size) {
    ThreadData data;
    data.arr = arr;
    data.left = 0;
    data.right = size - 1;
    data.depth = 0;
    
    parallel_merge_sort_thread(&data);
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

    double times[NUM_TRIALS];
    int valid_runs = 0;
    
    printf(" Parallel Merge Sort Performance Analysis \n");
    printf("Max Threads: %d, Threshold: %d\n, Trials per size: %d\n", MAX_THREADS, THRESHOLD, NUM_TRIALS);
    printf("%-10s %-15s %-15s %-10s\n", "Size", "Time (seconds)", "Time (ms)", "Status");
    
    srand(time(NULL));
    
    for (int i = 0; i < num_sizes; i++) {
        int size = sizes[i];
        int *arr = (int *)malloc(size * sizeof(int));
        
        if (arr == NULL) {
            printf("Memory allocation failed for size %d\n", size);
            continue;
        }
        
        double times[NUM_TRIALS];
        int valid_runs = 0;
        int sorting_failed =0 ;

        for (int trial = 0; trial < NUM_TRIALS; trial++){
            // generating random array
        generate_rand_arr(arr, size);
        
        // mesaruting exec time
        double start_time = get_time_seconds();
        parallel_merge_sort(arr, size);
        double end_time = get_time_seconds();
        
        double total_time = end_time - start_time;
        double total_ms = total_time * 1000.0;
        
        // verify sorting
        if (arr_sorted(arr, size)) {
            times[valid_runs++] = end_time - start_time;
        } else {
            sorting_failed = 1;
            printf("Warning: sorting failed in trial %d for size %d\n", trial+1, size);
        }
    }
        if (valid_runs > 0) {
            //here calculating the median 
             qsort(times, valid_runs, sizeof(double), compare);
             double median_time = times[valid_runs/2];
             double median_ms = median_time * 1000.0;

             printf("%-10d %-15.6f %-15.2f %-10s\n", 
                   size, median_time, median_ms, 
                   sorting_failed ? "Partial Fail" : "Sorted");
        } else {
            printf("%-10d %-15s %-15s %-10s\n", 
                   size, "N/A", "N/A", "All Failed");
        }
        
        free(arr);
    }
    
    return 0;
}