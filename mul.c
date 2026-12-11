/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i = 0;

    for (; i + 1 < N; i += 2) {
        int j = 0;

        for (; j + 7 < N; j += 8) {
            int top[8] = {0};
            int bottom[8] = {0};

            for (int k = 0; k < M; ++k) {
                int a = A[i][k];
                int d = A[i + 1][k];

                for (int c = 0; c < 8; ++c) {
                    int value = B[k][j + c];
                    top[c] += a * value;
                    bottom[c] += d * value;
                }
            }

            for (int c = 0; c < 8; ++c) {
                C[i][j + c] = top[c];
                C[i + 1][j + c] = bottom[c];
            }
        }

        /* 这一对行里剩下的列。 */
        for (; j < N; ++j) {
            int top = 0, bottom = 0;
            for (int k = 0; k < M; ++k) {
                top += A[i][k] * B[k][j];
                bottom += A[i + 1][k] * B[k][j];
            }
            C[i][j] = top;
            C[i + 1][j] = bottom;
        }
    }

    /* N 为奇数时剩下的最后一行。 */
    if (i < N) {
        for (int j = 0; j < N; ++j) {
            int sum = 0;
            for (int k = 0; k < M; ++k)
                sum += A[i][k] * B[k][j];
            C[i][j] = sum;
        }
    }
}


/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
