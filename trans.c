/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";

void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{       if (M == 64 && N == 64) {
        for (int row = 0; row < N; row += 8) {
            for (int col = 0; col < M; col += 8) {
                /* 1. 写入左上象限，暂存右上象限。 */
                for (int r = 0; r < 4; ++r) {
                    int values[8];
                    for (int c = 0; c < 8; ++c)
                        values[c] = A[row + r][col + c];

                    for (int c = 0; c < 4; ++c)
                        B[col + c][row + r] = values[c];
                    for (int c = 0; c < 4; ++c)
                        B[col + c][row + r + 4] = values[c + 4];
                }

                /* 2. 取出暂存值，补齐左边四行，再写右边四行。 */
                for (int c = 0; c < 4; ++c) {
                    int lower_left[4], staged[4];

                    for (int r = 0; r < 4; ++r)
                        lower_left[r] = A[row + 4 + r][col + c];
                    for (int r = 0; r < 4; ++r)
                        staged[r] = B[col + c][row + 4 + r];

                    for (int r = 0; r < 4; ++r)
                        B[col + c][row + 4 + r] = lower_left[r];
                    for (int r = 0; r < 4; ++r)
                        B[col + 4 + c][row + r] = staged[r];
                }

                /* 3. 转置右下象限。 */
                for (int r = 4; r < 8; ++r) {
                    int values[4];
                    for (int c = 0; c < 4; ++c)
                        values[c] = A[row + r][col + 4 + c];
                    for (int c = 0; c < 4; ++c)
                        B[col + 4 + c][row + r] = values[c];
                }
            }
        }
        return;
    }
    if (M == 32 && N == 32) {
        for (int row = 0; row < N; row += 8) {
            for (int col = 0; col < M; col += 8) {
                for (int i = row; i < row + 8; ++i) {
                    int a0 = A[i][col];
                    int a1 = A[i][col + 1];
                    int a2 = A[i][col + 2];
                    int a3 = A[i][col + 3];
                    int a4 = A[i][col + 4];
                    int a5 = A[i][col + 5];
                    int a6 = A[i][col + 6];
                    int a7 = A[i][col + 7];

                    B[col][i]     = a0;
                    B[col + 1][i] = a1;
                    B[col + 2][i] = a2;
                    B[col + 3][i] = a3;
                    B[col + 4][i] = a4;
                    B[col + 5][i] = a5;
                    B[col + 6][i] = a6;
                    B[col + 7][i] = a7;
                }
            }
        }
        return;
    }

        for (int row = 0; row < N; row += 16) {
        for (int col = 0; col < M; col += 16) {
            for (int i = row; i < row + 16 && i < N; ++i) {
                for (int j = col; j < col + 16 && j < M; ++j) {
                    B[j][i] = A[i][j];
                }
            }
        }
    }
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

