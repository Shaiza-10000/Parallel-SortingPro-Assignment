#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <mpi.h> // Include MPI header

using namespace std;

#define N 5000 

void init_matrix(vector<vector<int>>& mat) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            mat[i][j] = rand() % 10;
        }
    }
}

// Sequential Matrix Multiplication (Run by the single MPI process)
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

int main(int argc, char* argv[]) {
    // Standard MPI initialization
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        // Only the master process (rank 0) performs the calculation
        srand(time(NULL));

        vector<vector<int>> A(N, vector<int>(N));
        vector<vector<int>> B(N, vector<int>(N));
        vector<vector<int>> C(N, vector<int>(N, 0));

        init_matrix(A);
        init_matrix(B);

        double start_time = MPI_Wtime(); // MPI specific timer
        
        // Single process calculation
        multiply_matrix(A, B, C);

        double end_time = MPI_Wtime();
        double elapsed_time = end_time - start_time;

        cout << "Matrix Size (N): " << N << "x" << N << endl;
        cout << "MPI Time (s) with " << size << " process(es): " << elapsed_time << endl;
    }

    MPI_Finalize();
    return 0;
}
