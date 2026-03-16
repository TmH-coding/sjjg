/*
 * ============================================================
 *  32. 前缀和与差分数组（Prefix Sum & Difference Array）
 * ============================================================
 *
 * 【前缀和】
 *   prefix[i] = arr[0] + arr[1] + ... + arr[i-1]
 *   区间和 sum[l..r] = prefix[r+1] - prefix[l]   O(1)
 *   空间换时间: 预处理 O(n)，之后每次查询 O(1)
 *
 *   二维前缀和: 矩阵中任意子矩阵的和也能 O(1) 查询
 *
 * 【差分数组】
 *   diff[i] = arr[i] - arr[i-1]  (diff[0] = arr[0])
 *   前缀和还原: arr[i] = diff[0] + diff[1] + ... + diff[i]
 *
 *   核心用途: 区间加法 O(1)
 *   对 [l, r] 区间每个元素加 val:
 *     diff[l] += val; diff[r+1] -= val;
 *   最后做一次前缀和还原
 *
 * 案例1: 一维前缀和 - 区间求和
 * 案例2: 二维前缀和 - 子矩阵求和
 * 案例3: 差分数组  - 区间加法
 */

#include <stdio.h>
#include <string.h>

/* ================================================================
 * 案例 1: 一维前缀和
 * ================================================================ */
void prefixSum1D() {
    printf("【案例 1: 一维前缀和】\n");
    int arr[] = {2, 4, 1, 5, 3, 7, 2};
    int n = 7;

    /* 构建前缀和数组 (prefix[0]=0, prefix[i]=sum of arr[0..i-1]) */
    int prefix[8] = {0};
    for (int i = 0; i < n; i++)
        prefix[i + 1] = prefix[i] + arr[i];

    printf("  arr[]:    "); for (int i=0; i<n; i++) printf("%2d ", arr[i]); printf("\n");
    printf("  prefix[]: "); for (int i=0; i<=n; i++) printf("%2d ", prefix[i]); printf("\n");

    /* 区间查询 */
    int l = 2, r = 5;
    printf("  sum[%d..%d] = prefix[%d] - prefix[%d] = %d - %d = %d\n",
           l, r, r+1, l, prefix[r+1], prefix[l], prefix[r+1] - prefix[l]);
    printf("  验证: 1+5+3+7 = 16\n\n");
}

/* ================================================================
 * 案例 2: 二维前缀和 - 子矩阵求和
 *
 * prefix[i][j] = 左上角 (0,0) 到 (i-1,j-1) 的矩阵元素和
 *
 * 子矩阵 (r1,c1) 到 (r2,c2) 的和:
 *   = prefix[r2+1][c2+1] - prefix[r1][c2+1]
 *     - prefix[r2+1][c1] + prefix[r1][c1]
 *
 * (容斥原理)
 * ================================================================ */
void prefixSum2D() {
    printf("【案例 2: 二维前缀和】\n");
    int matrix[3][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}
    };
    int rows = 3, cols = 4;

    int prefix[4][5];
    memset(prefix, 0, sizeof(prefix));

    for (int i = 1; i <= rows; i++)
        for (int j = 1; j <= cols; j++)
            prefix[i][j] = matrix[i-1][j-1] + prefix[i-1][j]
                          + prefix[i][j-1] - prefix[i-1][j-1];

    printf("  矩阵:\n");
    for (int i = 0; i < rows; i++) {
        printf("    ");
        for (int j = 0; j < cols; j++) printf("%3d", matrix[i][j]);
        printf("\n");
    }

    /* 查询子矩阵 (1,1) 到 (2,3) 的和 */
    int r1 = 1, c1 = 1, r2 = 2, c2 = 3;
    int sum = prefix[r2+1][c2+1] - prefix[r1][c2+1]
            - prefix[r2+1][c1] + prefix[r1][c1];
    printf("  子矩阵 (%d,%d)->(%d,%d) 的和 = %d\n", r1, c1, r2, c2, sum);
    printf("  验证: 6+7+8+10+11+12 = 54\n\n");
}

/* ================================================================
 * 案例 3: 差分数组 - 区间加法
 *
 * 问题: 对数组进行多次区间加法操作，最后输出结果。
 * 朴素: 每次操作 O(n) -> 总 O(n*q)
 * 差分: 每次操作 O(1) -> 总 O(n+q)
 * ================================================================ */
void differenceArray() {
    printf("【案例 3: 差分数组 - 区间加法】\n");
    int n = 8;
    int arr[8] = {0}; /* 初始全 0 */

    /* 差分数组 */
    int diff[9] = {0};

    /* 操作: 对 [l, r] 区间每个元素加 val */
    int ops[][3] = {
        {1, 4, 3},  /* [1,4] 加 3 */
        {2, 6, 5},  /* [2,6] 加 5 */
        {0, 3, -2}  /* [0,3] 加 -2 */
    };
    int numOps = 3;

    for (int i = 0; i < numOps; i++) {
        int l = ops[i][0], r = ops[i][1], val = ops[i][2];
        diff[l] += val;
        if (r + 1 < n) diff[r + 1] -= val;
        printf("  操作: [%d, %d] 加 %d -> diff[%d]+=%d, diff[%d]-=%d\n",
               l, r, val, l, val, r+1, val);
    }

    /* 前缀和还原 */
    arr[0] = diff[0];
    for (int i = 1; i < n; i++)
        arr[i] = arr[i - 1] + diff[i];

    printf("\n  差分数组 diff[]: ");
    for (int i = 0; i < n; i++) printf("%3d", diff[i]);
    printf("\n  还原后  arr[]:  ");
    for (int i = 0; i < n; i++) printf("%3d", arr[i]);
    printf("\n");

    printf("\n  验证 (手动模拟):\n");
    printf("    初始:        0  0  0  0  0  0  0  0\n");
    printf("    [1,4]+3:     0  3  3  3  3  0  0  0\n");
    printf("    [2,6]+5:     0  3  8  8  8  5  5  0\n");
    printf("    [0,3]-2:    -2  1  6  6  8  5  5  0\n");
}

int main() {
    printf("============================================\n");
    printf("  前缀和 & 差分数组\n");
    printf("============================================\n\n");

    prefixSum1D();
    prefixSum2D();
    differenceArray();

    return 0;
}
