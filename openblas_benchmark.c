#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <cblas.h>

extern void openblas_set_num_threads(int num_threads);
extern int openblas_get_num_threads(void);

int main() {
    int n = 2000; // 2000x2000 matrices
    printf("--- OpenBLAS Performance & Threading Test ---\n");
    printf("Allocating %dx%d matrices...\n", n, n);

    double *A = (double *)malloc(n * n * sizeof(double));
    double *B = (double *)malloc(n * n * sizeof(double));
    double *C = (double *)malloc(n * n * sizeof(double));

    // Fill with random data
    for (int i = 0; i < n * n; i++) {
        A[i] = (double)rand() / RAND_MAX;
        B[i] = (double)rand() / RAND_MAX;
        C[i] = 0.0;
    }

    // Test scaling across 1, 2, 4, and 8 threads
    int threads[] = {1, 2, 4, 8};
    for (int t = 0; t < 4; t++) {
        openblas_set_num_threads(threads[t]);
        
        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC, &start);

        // Perform the heavy matrix multiplication
        cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
                    n, n, n, 1.0, A, n, B, n, 0.0, C, n);

        clock_gettime(CLOCK_MONOTONIC, &end);
        double time_spent = (end.tv_sec - start.tv_sec) +
                            (end.tv_nsec - start.tv_nsec) / 1e9;

        // FLOPs for NxN matrix multiplication = 2 * N^3
        double gflops = (2.0 * n * n * n) / (time_spent * 1e9);

        printf("Threads: %d | Time: %6.3f sec | Performance: %8.2f GFLOP/s\n", 
               openblas_get_num_threads(), time_spent, gflops);
    }

    free(A); free(B); free(C);
    printf("\n Benchmark complete!\n");
    return 0;
}

