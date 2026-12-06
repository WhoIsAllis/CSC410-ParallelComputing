#include "matrixMul.h"
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, processCount;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &processCount);

    const int rowsPerRank = N / processCount;
    const int extraRows = N % processCount;
    const int localRows = rowsPerRank + (rank < extraRows);
    const int localCount = localRows * N;
    const int matrixCount = N * N;

    const int localCapacity = localCount > 0 ? localCount : 1;
    int *localA = malloc((size_t)localCapacity * sizeof *localA);
    int *localC = malloc((size_t)localCapacity * sizeof *localC);
    int *B = malloc((size_t)matrixCount * sizeof *B);
    int *A = NULL;
    int *C = NULL;
    int *counts = NULL;
    int *displacements = NULL;

    if (rank == 0) {
        A = malloc((size_t)matrixCount * sizeof *A);
        C = malloc((size_t)matrixCount * sizeof *C);
        counts = malloc((size_t)processCount * sizeof *counts);
        displacements = malloc((size_t)processCount * sizeof *displacements);
    }
    if (!localA || !localC || !B || (rank == 0 && (!A || !C || !counts || !displacements))) {
        fprintf(stderr, "Rank %d: matrix allocation failed.\n", rank);
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    if (rank == 0) {
        int offset = 0;
        for (int worker = 0; worker < processCount; ++worker) {
            counts[worker] = (rowsPerRank + (worker < extraRows)) * N;
            displacements[worker] = offset;
            offset += counts[worker];
        }
        for (int i = 0; i < matrixCount; ++i) {
            A[i] = 1;
            B[i] = 1;
        }
    }

    MPI_Barrier(MPI_COMM_WORLD);
    const double start = MPI_Wtime();
    MPI_Bcast(B, matrixCount, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatterv(A, counts, displacements, MPI_INT, localA, localCount, MPI_INT, 0, MPI_COMM_WORLD);

    for (int i = 0; i < localRows; ++i) {
        for (int j = 0; j < N; ++j) {
            int sum = 0;
            for (int k = 0; k < N; ++k) {
                sum += localA[i * N + k] * B[k * N + j];
            }
            localC[i * N + j] = sum;
        }
    }

    MPI_Gatherv(localC, localCount, MPI_INT, C, counts, displacements, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        const double elapsed = MPI_Wtime() - start;
        printf("%d MPI process(es)\n", processCount);
        printf("Result: C[0][0] = %d\n", C[0]);
        printf("Elapsed Time: %.6f seconds\n", elapsed);
    }

    free(displacements);
    free(counts);
    free(C);
    free(A);
    free(B);
    free(localC);
    free(localA);
    MPI_Finalize();
    return EXIT_SUCCESS;
}
