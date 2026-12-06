CSC 410 - Assignment 4: MPI

Requirements
---------------------------------------------------------------------

- Linux or Windows Subsystem for Linux (WSL)
- A C compiler with C11 support and an MPI installation that provides
  mpicc and mpiexec

On a Windows machine, open PowerShell and run wsl in the in the "A4 - MPI" directory.
Run the commands below from this directory. 
The -O2 flag enables optimization. Change -n 2 to -n 1, -n 4, or -n 6 for the other MPI runs.


Task 1 - Matrix Multiplication
---------------------------------------------------------------------
mpicc -O2 -std=c11 -Wall -Wextra matrixMul/mainM.c -o /tmp/matrix_mpi
mpiexec -n 2 /tmp/matrix_mpi


Task 2 - Sieve of Eratosthenes
---------------------------------------------------------------------
mpicc -O2 -std=c11 -Wall -Wextra prime.c -lm -o /tmp/prime_mpi
mpiexec -n 2 /tmp/prime_mpi


Task 3 - Trapezoidal Rule Integration
---------------------------------------------------------------------
mpicc -O2 -std=c11 -Wall -Wextra numIntegrate.c -o /tmp/integrate_mpi
mpiexec -n 2 /tmp/integrate_mpi
