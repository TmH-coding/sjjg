/*
 * ============================================================
 *  34. 矩阵快速幂（Matrix Exponentiation）
 * ============================================================
 *
 * 【核心思想】
 *   将快速幂 (二进制取幂) 推广到矩阵运算。
 *   用于加速线性递推关系的计算。
 *
 * 【经典应用: 斐波那契数列】
 *   F(n) = F(n-1) + F(n-2) 可以写成矩阵形式:
 *
 *   | F(n)   |   | 1  1 |^(n-1)   | F(1) |
 *   | F(n-1) | = | 1  0 |       * | F(0) |
 *
 *   求 F(n) 就是求矩阵的 (n-1) 次幂，用快速幂 O(log n)
 *
 * 【适用场景】
 *   任何 k 阶线性递推: f(n) = c1*f(n-1) + c2*f(n-2) + ... + ck*f(n-k)
 *   都可以构造 k×k 矩阵，用矩阵快速幂在 O(k³ log n) 时间内求解。
 *
 *   比朴素递推 O(n) 快得多（当 n 非常大时，如 n=10^18）
 *
 * 时间: O(k³ log n)    k=矩阵大小
 */

#include <stdio.h>
#include <string.h>

#define MAXK 4
#define MOD 1000000007LL

typedef long long ll;

typedef struct {
    ll a[MAXK][MAXK];
    int n; /* 矩阵大小 n×n */
} Matrix;

/* 矩阵乘法 */
Matrix multiply(Matrix A, Matrix B) {
    Matrix C;
    C.n = A.n;
    memset(C.a, 0, sizeof(C.a));
    for (int i = 0; i < A.n; i++)
        for (int k = 0; k < A.n; k++)
            if (A.a[i][k])
                for (int j = 0; j < A.n; j++)
                    C.a[i][j] = (C.a[i][j] + A.a[i][k] * B.a[k][j]) % MOD;
    return C;
}

/* 单位矩阵 */
Matrix identity(int n) {
    Matrix I;
    I.n = n;
    memset(I.a, 0, sizeof(I.a));
    for (int i = 0; i < n; i++) I.a[i][i] = 1;
    return I;
}

/* 矩阵快速幂: M^exp */
Matrix matPow(Matrix M, ll exp) {
    Matrix result = identity(M.n);
    while (exp > 0) {
        if (exp & 1)
            result = multiply(result, M);
        M = multiply(M, M);
        exp >>= 1;
    }
    return result;
}

void printMatrix(Matrix M, const char *name) {
    printf("  %s:\n", name);
    for (int i = 0; i < M.n; i++) {
        printf("    ");
        for (int j = 0; j < M.n; j++)
            printf("%12lld", M.a[i][j]);
        printf("\n");
    }
}

/* ================================================================
 * 案例 1: 斐波那契数列 F(n) mod 10^9+7
 * | F(n)   |   | 1 1 |^(n-1)   | 1 |
 * | F(n-1) | = | 1 0 |       * | 0 |
 * ================================================================ */
ll fibonacci(ll n) {
    if (n <= 1) return n;
    Matrix M;
    M.n = 2;
    M.a[0][0] = 1; M.a[0][1] = 1;
    M.a[1][0] = 1; M.a[1][1] = 0;

    Matrix result = matPow(M, n - 1);
    return result.a[0][0]; /* F(n) = result[0][0] * F(1) + result[0][1] * F(0) */
}

/* ================================================================
 * 案例 2: 三阶递推
 * f(n) = 2*f(n-1) + f(n-2) + 3*f(n-3)
 * f(0)=1, f(1)=1, f(2)=3
 *
 * | f(n)   |   | 2 1 3 |^(n-2)   | f(2) |
 * | f(n-1) | = | 1 0 0 |       * | f(1) |
 * | f(n-2) |   | 0 1 0 |         | f(0) |
 * ================================================================ */
ll tripleRecurrence(ll n) {
    if (n == 0 || n == 1) return 1;
    if (n == 2) return 3;

    Matrix M;
    M.n = 3;
    M.a[0][0] = 2; M.a[0][1] = 1; M.a[0][2] = 3;
    M.a[1][0] = 1; M.a[1][1] = 0; M.a[1][2] = 0;
    M.a[2][0] = 0; M.a[2][1] = 1; M.a[2][2] = 0;

    Matrix result = matPow(M, n - 2);
    return (result.a[0][0] * 3 + result.a[0][1] * 1 + result.a[0][2] * 1) % MOD;
}

int main() {
    printf("============================================\n");
    printf("  矩阵快速幂\n");
    printf("============================================\n\n");

    /* 案例 1: 斐波那契 */
    printf("【案例 1: 斐波那契数列 (mod 10^9+7)】\n");
    ll testN[] = {10, 50, 100, 1000000000LL};
    for (int i = 0; i < 4; i++) {
        printf("  F(%lld) = %lld\n", testN[i], fibonacci(testN[i]));
    }

    printf("\n  矩阵形式:\n");
    printf("  |F(n)  | = |1 1|^(n-1) * |1|\n");
    printf("  |F(n-1)|   |1 0|         |0|\n");

    Matrix M; M.n = 2;
    M.a[0][0]=1; M.a[0][1]=1; M.a[1][0]=1; M.a[1][1]=0;
    Matrix M4 = matPow(M, 4);
    printf("\n  |1 1|^4 = \n"); printMatrix(M4, "|1 1|^4");
    printf("  F(5) = %lld (验证: 5)\n", M4.a[0][0]);

    /* 案例 2: 三阶递推 */
    printf("\n【案例 2: 三阶递推 f(n) = 2f(n-1)+f(n-2)+3f(n-3)】\n");
    printf("  f(0)=1, f(1)=1, f(2)=3\n");
    for (int i = 0; i <= 8; i++) {
        printf("  f(%d) = %lld\n", i, tripleRecurrence(i));
    }

    return 0;
}
