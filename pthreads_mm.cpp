#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <pthread.h> // Include Pthreads header

using namespace std;

#define N 5000
#define NUM_THREADS 4

// Global matrices (since Pthreads use shared memory)
vector<vector<int>> A(N, vector<int>(N));
vector<vector<int>> B(N, vector<int>(N));
vector<vector<int>> C(N, vector<int>(N, 0));

// Structure to pass arguments to the thread function
struct ThreadArgs {
    int thread_id;
    int start_row;
    int end_row;
};

// Thread function: calculates rows from start_row to end_row
void* multiply_rows(void* arg) {
    ThreadArgs* args = (ThreadArgs*)arg;
    
    for (int i = args->start_row; i < args->end_row; ++i) {
        for (int j = 0; j < N; ++j) {
            int sum = 0;
            for (int k = 0; k < N; ++k) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
    pthread_exit(NULL);
}

void init_matrix(vector<vector<int>>& mat) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            mat[i][j] = rand() % 10;
        }
    }
}

int main() {
    srand(time(NULL));
    init_matrix(A);
    init_matrix(B);

    pthread_t threads[NUM_THREADS];
    ThreadArgs thread_args[NUM_THREADS];
    
    int chunk_size = N / NUM_THREADS;
    
    clock_t start = clock();

    // Create threads and assign work chunks
    for (int t = 0; t < NUM_THREADS; ++t) {
        thread_args[t].thread_id = t;
        thread_args[t].start_row = t * chunk_size;
        
        // Handle the last thread's remaining rows
        if (t == NUM_THREADS - 1) {
            thread_args[t].end_row = N;
        } else {
            thread_args[t].end_row = (t + 1) * chunk_size;
        }
        
        pthread_create(&threads[t], NULL, multiply_rows, (void*)&thread_args[t]);
    }

    // Wait for all threads to complete
    for (int t = 0; t < NUM_THREADS; ++t) {
        pthread_join(threads[t], NULL);
    }

    clock_t end = clock();
    double elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;

    cout << "Matrix Size (N): " << N << "x" << N << endl;
    cout << "Pthreads Time (s) with " << NUM_THREADS << " threads: " << elapsed_time << endl;

    return 0;
}
