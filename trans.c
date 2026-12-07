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
{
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

    if (M == 64 && N == 64) {
        for (int row = 0; row < N; row += 8) {
            for (int col = 0; col < M; col += 8) {
                /* 转置上四行，右半边先暂存在 B 小块的右上角。 */
                for (int i = 0; i < 4; ++i) {
                    int a0 = A[row + i][col];
                    int a1 = A[row + i][col + 1];
                    int a2 = A[row + i][col + 2];
                    int a3 = A[row + i][col + 3];
                    int a4 = A[row + i][col + 4];
                    int a5 = A[row + i][col + 5];
                    int a6 = A[row + i][col + 6];
                    int a7 = A[row + i][col + 7];

                    B[col][row + i]     = a0;
                    B[col + 1][row + i] = a1;
                    B[col + 2][row + i] = a2;
                    B[col + 3][row + i] = a3;

                    B[col][row + i + 4]     = a4;
                    B[col + 1][row + i + 4] = a5;
                    B[col + 2][row + i + 4] = a6;
                    B[col + 3][row + i + 4] = a7;
                }

                /* 读出暂存值，填好 B 的右上角，再把暂存值搬到左下角。 */
                for (int j = 0; j < 4; ++j) {
                    int a0 = A[row + 4][col + j];
                    int a1 = A[row + 5][col + j];
                    int a2 = A[row + 6][col + j];
                    int a3 = A[row + 7][col + j];

                    int t0 = B[col + j][row + 4];
                    int t1 = B[col + j][row + 5];
                    int t2 = B[col + j][row + 6];
                    int t3 = B[col + j][row + 7];

                    B[col + j][row + 4] = a0;
                    B[col + j][row + 5] = a1;
                    B[col + j][row + 6] = a2;
                    B[col + j][row + 7] = a3;

                    B[col + j + 4][row]     = t0;
                    B[col + j + 4][row + 1] = t1;
                    B[col + j + 4][row + 2] = t2;
                    B[col + j + 4][row + 3] = t3;
                }

                /* 转置右下角，完成这个 8×8 小块。 */
                for (int i = 4; i < 8; ++i) {
                    int a0 = A[row + i][col + 4];
                    int a1 = A[row + i][col + 5];
                    int a2 = A[row + i][col + 6];
                    int a3 = A[row + i][col + 7];

                    B[col + 4][row + i] = a0;
                    B[col + 5][row + i] = a1;
                    B[col + 6][row + i] = a2;
                    B[col + 7][row + i] = a3;
                }
            }
        }
        return;
    }

    /* 61×67 等尺寸使用带边界检查的 16×16 分块。 */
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

