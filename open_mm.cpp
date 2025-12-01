#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <omp.h> // Include OpenMP header

using namespace std;

#define N 5000 
#define NUM_THREADS 4 // Define the number of threads for the test

void init_matrix(vector<vector<int>>& mat) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            mat[i][j] = rand() % 10;
        }
    }
}

void multiply_matrix_omp(const vector<vector<int>>& A, 
                         const vector<vector<int>>& B, 
                         vector<vector<int>>& C) {
    
    // Set the number of threads
    omp_set_num_threads(NUM_THREADS);

    // Parallelize the outer loop. Each thread calculates a different row (i) of C.
    #pragma omp parallel for 
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            int sum = 0;
            for (int k = 0; k < N; ++k) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
}

int main() {
    srand(time(NULL));
    vector<vector<int>> A(N, vector<int>(N));
    vector<vector<int>> B(N, vector<int>(N));
    vector<vector<int>> C(N, vector<int>(N, 0));

    init_matrix(A);
    init_matrix(B);

    double start_time = omp_get_wtime(); // OpenMP specific timer
    
    multiply_matrix_omp(A, B, C);

    double end_time = omp_get_wtime();
    double elapsed_time = end_time - start_time;

    cout << "Matrix Size (N): " << N << "x" << N << endl;
    cout << "OpenMP Time (s) with " << NUM_THREADS << " threads: " << elapsed_time << endl;

    return 0;
}
