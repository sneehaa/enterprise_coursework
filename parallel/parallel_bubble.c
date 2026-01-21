#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define NUM_THREADS 4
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
    int size;
    int start_index;
    int thread_id;
} ThreadData;

//barrier manually created
typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    int count;
    int waiting;
} barrier_t;

barrier_t barrier;

void barrier_init(barrier_t *b, int count) {
    b->count = count;
    b->waiting = 0;
    pthread_mutex_init(&b->mutex, NULL);
    pthread_cond_init(&b->cond, NULL);
}

void barrier_wait(barrier_t *b) {
    pthread_mutex_lock(&b->mutex);
    b->waiting++;
    
    if (b->waiting < b->count) {
        pthread_cond_wait(&b->cond, &b->mutex);
    } else {
        b->waiting = 0;
        pthread_cond_broadcast(&b->cond);
    }
    
    pthread_mutex_unlock(&b->mutex);
}

void barrier_destroy(barrier_t *b) {
    pthread_mutex_destroy(&b->mutex);
    pthread_cond_destroy(&b->cond);
}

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

//function for odd-even transposition sort
void *odd_even_sort_thread(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int *arr = data->arr;
    int size = data->size;
    int thread_id = data->thread_id;
    
    for (int phase = 0; phase < size; phase++) {
        // for determining if its an even or odd phase
        int start = phase % 2;

         // each thread processes a subset of pairs
        for (int i = start + 2 * thread_id; i < size - 1; i += 2 * NUM_THREADS) {
    if (arr[i] > arr[i + 1]) {
        int temp = arr[i];
        arr[i] = arr[i + 1];
        arr[i + 1] = temp;
    }
}

        
         //synchronizinf sabai threads after each phase
        barrier_wait(&barrier);
    }
    
    return NULL;
}

// parallel bubble sort using odd even 
void parallel_bubble_sort(int *arr, int size) {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    
    // initializing barrier for synchronizing thread
    barrier_init(&barrier, NUM_THREADS);

    // creating threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].arr = arr;
        thread_data[i].size = size;
        thread_data[i].thread_id = i;
        pthread_create(&threads[i], NULL, odd_even_sort_thread, &thread_data[i]);
    }
    
 // waiting for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
 // the. destrying barrier
    barrier_destroy(&barrier);
}

// time in seconds for accuracy
double get_time_seconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1000000000.0;
}

int main() {
    int sizes[] = {1000, 2000, 5000, 10000, 20000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    printf("Parallel Bubble Sort Performance Analysis \n");
    printf("Number of Threads: %d, Trials per size: %d\n", NUM_THREADS, NUM_TRIALS);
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
        parallel_bubble_sort(arr, size);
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