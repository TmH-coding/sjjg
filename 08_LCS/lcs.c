/*
 * ============================================================
 *  8. 最长公共子序列（Longest Common Subsequence, LCS）
 * ============================================================
 *
 * 【问题描述】
 *   给定两个字符串（或序列），找出它们共同拥有的最长子序列。
 *   子序列不要求连续，但要求保持原来的相对顺序。
 *
 *   例如: X = "ABCBDAB", Y = "BDCAB"
 *   LCS = "BCAB"，长度为 4
 *
 * 【核心思想 —— 动态规划】
 *   定义 dp[i][j] 表示 X 的前 i 个字符和 Y 的前 j 个字符的 LCS 长度。
 *
 *   状态转移方程:
 *     如果 X[i-1] == Y[j-1]:  dp[i][j] = dp[i-1][j-1] + 1
 *     否则:                    dp[i][j] = max(dp[i-1][j], dp[i][j-1])
 *
 *   边界条件: dp[0][j] = dp[i][0] = 0
 *
 * 【时间复杂度】O(m * n)   m, n 分别为两个字符串的长度
 * 【空间复杂度】O(m * n)   可以用滚动数组优化到 O(min(m, n))
 */

#include <stdio.h>
#include <string.h>

#define MAX_LEN 1000

int dp[MAX_LEN + 1][MAX_LEN + 1];

/* 返回两个整数中的较大值 */
int max(int a, int b) {
    return a > b ? a : b;
}

/* 计算 LCS 长度，并填充 dp 表 */
int lcsLength(const char *X, const char *Y, int m, int n) {
    /* 边界初始化 */
    for (int i = 0; i <= m; i++) dp[i][0] = 0;
    for (int j = 0; j <= n; j++) dp[0][j] = 0;

    /* 填表 */
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[m][n];
}

/* 回溯 dp 表，打印一个 LCS */
void printLCS(const char *X, int i, int j) {
    if (i == 0 || j == 0) return;

    if (dp[i][j] == dp[i - 1][j - 1] + 1 && X[i - 1] != '\0') {
        /* 检查是否是由对角线转移过来的（字符相等） */
        if (dp[i][j] != dp[i - 1][j] && dp[i][j] != dp[i][j - 1]) {
            printLCS(X, i - 1, j - 1);
            printf("%c", X[i - 1]);
            return;
        }
    }
    /* 否则从上方或左方回溯 */
    if (dp[i - 1][j] >= dp[i][j - 1]) {
        printLCS(X, i - 1, j);
    } else {
        printLCS(X, i, j - 1);
    }
}

int main() {
    char X[] = "ABCBDAB";
    char Y[] = "BDCAB";
    int m = strlen(X);
    int n = strlen(Y);

    int len = lcsLength(X, Y, m, n);
    printf("字符串 X: %s\n", X);
    printf("字符串 Y: %s\n", Y);
    printf("最长公共子序列长度: %d\n", len);
    printf("一个最长公共子序列: ");
    printLCS(X, m, n);
    printf("\n");

    /* 打印 dp 表 */
    printf("\nDP 表:\n    ");
    for (int j = 0; j < n; j++) printf("  %c", Y[j]);
    printf("\n");
    for (int i = 0; i <= m; i++) {
        if (i == 0) printf("  ");
        else        printf("%c ", X[i - 1]);
        for (int j = 0; j <= n; j++) {
            printf("%2d ", dp[i][j]);
        }
        printf("\n");
    }

    return 0;
}
