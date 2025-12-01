# Define the C++ compiler and standard flags
CC = g++
CFLAGS = -Wall -std=c++11 -O3 # -O3 for optimized benchmarking

# Executable and Source File Names
SEQ_EXEC = sequential_mm
PTHREADS_EXEC = pthreads_mm
OPENMP_EXEC = openmp_mm
MPI_EXEC = mpi_mm

SEQ_SRC = sequential_mm.cpp
PTHREADS_SRC = pthreads_mm.cpp
OPENMP_SRC = openmp_mm.cpp
MPI_SRC = mpi_mm.cpp

# Default target: builds all four programs
all: $(SEQ_EXEC) $(PTHREADS_EXEC) $(OPENMP_EXEC) $(MPI_EXEC)

# 1. Sequential Version
$(SEQ_EXEC): $(SEQ_SRC)
	$(CC) $(CFLAGS) $< -o $@

# 2. Pthreads Version (Requires -pthread flag)
$(PTHREADS_EXEC): $(PTHREADS_SRC)
	$(CC) $(CFLAGS) -pthread $< -o $@

# 3. OpenMP Version (Requires -fopenmp flag)
$(OPENMP_EXEC): $(OPENMP_SRC)
	$(CC) $(CFLAGS) -fopenmp $< -o $@

# 4. MPI Version (Requires mpic++ wrapper)
$(MPI_EXEC): $(MPI_SRC)
	mpic++ $(CFLAGS) $< -o $@

# Target to clean up compiled executables
clean:
	rm -f $(SEQ_EXEC) $(PTHREADS_EXEC) $(OPENMP_EXEC) $(MPI_EXEC)
