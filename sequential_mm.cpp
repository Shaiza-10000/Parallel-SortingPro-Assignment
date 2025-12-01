#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>

using namespace std;

// Define matrix size (N x N)
#define N 5000 

// Function to initialize a matrix with random values
void init_matrix(vector<vector<int>>& mat) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            mat[i][j] = rand() % 10;
        }
    }
}

// Sequential Matrix Multiplication
void multiply_matrix(const vector<vector<int>>& A, 
                     const vector<vector<int>>& B, 
                     vector<vector<int>>& C) {
    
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
    // Seed the random number generator
    srand(time(NULL));

    // Initialize matrices A, B, and result matrix C
    vector<vector<int>> A(N, vector<int>(N));
    vector<vector<int>> B(N, vector<int>(N));
    vector<vector<int>> C(N, vector<int>(N, 0));

    init_matrix(A);
    init_matrix(B);

    clock_t start = clock(); // Start time measurement
    
    multiply_matrix(A, B, C);

    clock_t end = clock(); // End time measurement
    double elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;

    cout << "Matrix Size (N): " << N << "x" << N << endl;
    cout << "Sequential Time (s): " << elapsed_time << endl;

    // Optional: Print a single element for verification
    // cout << "C[0][0]: " << C[0][0] << endl; 

    return 0;
}
