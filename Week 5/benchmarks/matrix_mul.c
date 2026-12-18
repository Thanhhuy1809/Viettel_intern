#include <stdint.h>
#include <stdio.h>

#define N 96

static int32_t A[N][N];
static int32_t B[N][N];
static int32_t C[N][N];

int main(void)
{
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = (i * 3 + j * 7) % 17 - 8;
            B[i][j] = (i * 5 + j * 11) % 19 - 9;
        }
    }

    for (int i = 0; i < N; i++) {
        for (int k = 0; k < N; k++) {
            int32_t value = A[i][k];

            for (int j = 0; j < N; j++) {
                C[i][j] += value * B[k][j];
            }
        }
    }

    int64_t checksum = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            checksum += C[i][j];
        }
    }

    printf("Benchmark: Matrix Multiplication\n");
    printf("Matrix size: %d x %d\n", N, N);
    printf("Checksum: %lld\n", (long long)checksum);

    return 0;
}
