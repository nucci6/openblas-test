#include <stdio.h>
#include <cblas.h>

// OpenBLAS specific extension functions
extern char* openblas_get_config(void);
extern char* openblas_get_corename(void);

int main() {
    printf("--- OpenBLAS Sanity Check ---\n");
    printf("OpenBLAS Config: %s\n", openblas_get_config());
    printf("Detected CPU Core: %s\n\n", openblas_get_corename());

    int n = 2;
    // 2x2 Matrices
    double A[] = {1.0, 2.0, 3.0, 4.0};
    double B[] = {5.0, 6.0, 7.0, 8.0};
    double C[] = {0.0, 0.0, 0.0, 0.0};

    printf("Performing 2x2 DGEMM (Matrix Multiplication)...\n");
    // C = 1.0 * A * B + 0.0 * C
    cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
                n, n, n, 1.0, A, n, B, n, 0.0, C, n);

    printf("Result Matrix:\n");
    printf("[%5.1f %5.1f]\n", C[0], C[1]);
    printf("[%5.1f %5.1f]\n", C[2], C[3]);

    // Expected result for this specific multiplication
    if (C[0] == 19.0 && C[1] == 22.0 && C[2] == 43.0 && C[3] == 50.0) {
        printf("\n OpenBLAS is linked and calculating correctly!\n");
    } else {
        printf("\nL Math error detected!\n");
    }
    return 0;
}
