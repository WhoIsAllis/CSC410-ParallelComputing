#include <stdio.h>
#include <mpi.h>

#define N 1000000000 // intervals

double f(double x)
{
    return 4.0 / (1.0 + x * x); 
}

int main(int argc, char *argv[])
{
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const double lowBound = 0.0;
    const double highBound = 1.0;
    const double width = (highBound - lowBound) / N;

    const long long interiorCount = N - 1;
    const int first = 1 + interiorCount * rank / size;
    const int end = 1 + interiorCount * (rank + 1) / size;

    MPI_Barrier(MPI_COMM_WORLD);
    const double start = MPI_Wtime();
    double localSum = 0.0;
    for (int i = first; i < end; ++i) {
        localSum += f(lowBound + i * width);
    }

    double sum = 0.0;
    MPI_Reduce(&localSum, &sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        const double pi = (sum + 0.5 * (f(lowBound) + f(highBound))) * width;
        const double elapsed = MPI_Wtime() - start;
        printf("%d MPI process(es)\n", size);
        printf("Estimated Pi: %.10f\n", pi);
        printf("Elapsed Time: %.6f seconds\n", elapsed);
    }

    MPI_Finalize();
    return 0;
}
