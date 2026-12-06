#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    const int n = 10000000;
    const int limit = (int)sqrt(n);
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const long long rangeSize = n - 1;
    const int low = 2 + rangeSize * rank / size;
    const int high = 2 + rangeSize * (rank + 1) / size;
    bool *baseComposite = calloc(limit + 1, sizeof *baseComposite);
    bool *composite = calloc(rangeSize / size + 1, sizeof *composite);
    
    if (!baseComposite || !composite) {
        fprintf(stderr, "Rank %d: sieve allocation failed.\n", rank);
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    MPI_Barrier(MPI_COMM_WORLD);
    const double start = MPI_Wtime();

    if (rank == 0) {
        for (int p = 2; p * p <= limit; ++p) {
            if (!baseComposite[p]) {
                for (int i = p * p; i <= limit; i += p) {
                    baseComposite[i] = true;
                }
            }
        }
    }
    MPI_Bcast(baseComposite, limit + 1, MPI_C_BOOL, 0, MPI_COMM_WORLD);

    for (int p = 2; p <= limit; ++p) {
        if (!baseComposite[p]) {
            int first = p * p;
            if (first < low) {
                first = ((low + p - 1) / p) * p;
            }

            for (int i = first; i < high; i += p) {
                composite[i - low] = true;
            }
        }
    }

    int localPrimes = 0;
    for (int i = low; i < high; ++i) {
        if (!composite[i - low]) {
            ++localPrimes;
        }
    }

    int totalPrimes = 0;
    MPI_Reduce(&localPrimes, &totalPrimes, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        const double elapsed = MPI_Wtime() - start;
        printf("%d MPI process(es)\n", size);
        printf("Prime Count: %d\n", totalPrimes);
        printf("Elapsed Time: %.6f seconds\n", elapsed);
    }

    free(composite);
    free(baseComposite);
    MPI_Finalize();
    return EXIT_SUCCESS;
}
