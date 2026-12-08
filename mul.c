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

void mul_submit(int M, int N, int A[N][M],
                int B[M][N], int C[N][N])
{
    int i, j, k, r, l;
    int a0, a1, a2, bv;

    /* 将C划分为3×4的小块 */
    for (i = 0; i < N; i += 3) {
        for (j = 0; j < N; j += 4) {

            /* 初始化当前小块的12个部分和 */
            int sum[3][4] = {{0}};

            /* 计算当前小块 */
            for (k = 0; k < M; k++) {

                /* 读取A中同一列的3个元素 */
                a0 = A[i][k];
                a1 = (i+1 < N) ? A[i+1][k] : 0;
                a2 = (i+2 < N) ? A[i+2][k] : 0;

                /* 按行读取B中的4个元素 */
                for (l = 0; l < 4 && j+l < N; l++) {
                    bv = B[k][j+l];

                    /* 每个B元素参与3次乘加 */
                    sum[0][l] += a0 * bv;
                    sum[1][l] += a1 * bv;
                    sum[2][l] += a2 * bv;
                }
            }

            /* 将计算完成的小块统一写入C */
            for (r = 0; r < 3 && i+r < N; r++) {
                for (l = 0; l < 4 && j+l < N; l++) {
                    C[i+r][j+l] = sum[r][l];
                }
            }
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
