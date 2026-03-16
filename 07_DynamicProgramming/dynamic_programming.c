/*
 * ============================================================
 *  7. 动态规划（Dynamic Programming, DP）
 * ============================================================
 *
 * 【核心思想】
 *   将复杂问题分解为重叠子问题，通过保存子问题的解（记忆化）避免重复计算。
 *
 * 【动态规划的两个关键特征】
 *   1. 最优子结构: 问题的最优解可以由子问题的最优解构造
 *   2. 重叠子问题: 同一个子问题会被多次求解
 *
 * 【两种实现方式】
 *   ┌───────────────┬──────────────────────┬──────────────────────┐
 *   │               │ 自顶向下 (Top-Down)   │ 自底向上 (Bottom-Up)  │
 *   ├───────────────┼──────────────────────┼──────────────────────┤
 *   │ 又称          │ 记忆化递归            │ 递推/制表法            │
 *   │ 方向          │ 从大问题到小问题      │ 从小问题到大问题       │
 *   │ 实现          │ 递归 + 缓存           │ 循环 + DP 表           │
 *   │ 特点          │ 只计算需要的子问题    │ 计算所有子问题         │
 *   └───────────────┴──────────────────────┴──────────────────────┘
 *
 * 【DP 解题步骤】
 *   1. 定义状态: 明确 dp[i] 或 dp[i][j] 代表什么
 *   2. 状态转移方程: dp[i] 如何由更小的子问题得到
 *   3. 边界条件: 最小子问题的解
 *   4. 计算顺序: 确保计算 dp[i] 时所依赖的值已经算好
 *   5. 结果: 从 dp 表中提取最终答案
 *
 * 【本文件演示四个经典 DP 问题】
 *   案例1: 斐波那契数列 (入门: 理解重叠子问题)
 *   案例2: 0-1 背包问题 (经典 DP)
 *   案例3: 零钱找零     (完全背包变形)
 *   案例4: 编辑距离     (字符串 DP)
 */

#include <stdio.h>
#include <string.h>

int min(int a, int b) { return a < b ? a : b; }
int max(int a, int b) { return a > b ? a : b; }

/* ================================================================
 * 案例 1: 斐波那契数列（Fibonacci）
 *
 * F(0)=0, F(1)=1, F(n) = F(n-1) + F(n-2)
 *
 * 朴素递归: O(2^n) —— 大量重复计算
 * 记忆化:   O(n)   —— 每个子问题只算一次
 * 递推:     O(n)   —— 自底向上填表
 * ================================================================ */

/* 朴素递归 (展示重叠子问题) */
int fibNaive(int n) {
    if (n <= 1) return n;
    return fibNaive(n - 1) + fibNaive(n - 2);
}

/* 记忆化递归 (自顶向下) */
int memo[100];
int fibMemo(int n) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n]; /* 已经计算过，直接返回 */
    memo[n] = fibMemo(n - 1) + fibMemo(n - 2);
    return memo[n];
}

/* 递推 (自底向上) */
int fibDP(int n) {
    if (n <= 1) return n;
    int dp[n + 1];
    dp[0] = 0;
    dp[1] = 1;
    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    return dp[n];
}

/* 空间优化: 只保留前两个值 O(1) */
int fibOptimized(int n) {
    if (n <= 1) return n;
    int prev2 = 0, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

/* ================================================================
 * 案例 2: 0-1 背包问题（0-1 Knapsack）
 *
 * 【问题】n 个物品，每个有重量 w[i] 和价值 v[i]，背包容量 W。
 *        每个物品只能选或不选，求最大价值。
 *
 * 【状态定义】
 *   dp[i][j] = 前 i 个物品，背包容量为 j 时的最大价值
 *
 * 【状态转移】
 *   不选第 i 个物品: dp[i][j] = dp[i-1][j]
 *   选第 i 个物品:   dp[i][j] = dp[i-1][j - w[i]] + v[i]  (需要 j >= w[i])
 *   dp[i][j] = max(不选, 选)
 *
 * 【时间】O(n*W)  【空间】O(n*W)，可优化为 O(W)
 * ================================================================ */

void knapsack01(int weights[], int values[], int n, int W) {
    int dp[n + 1][W + 1];

    /* 边界: 0个物品或0容量时，价值为0 */
    for (int i = 0; i <= n; i++) dp[i][0] = 0;
    for (int j = 0; j <= W; j++) dp[0][j] = 0;

    /* 填表 */
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= W; j++) {
            dp[i][j] = dp[i - 1][j]; /* 不选第 i 个 */
            if (j >= weights[i - 1]) {
                int withItem = dp[i - 1][j - weights[i - 1]] + values[i - 1];
                dp[i][j] = max(dp[i][j], withItem);
            }
        }
    }

    printf("  最大价值: %d\n", dp[n][W]);

    /* 回溯找出选了哪些物品 */
    printf("  选择的物品: ");
    int j = W;
    for (int i = n; i >= 1; i--) {
        if (dp[i][j] != dp[i - 1][j]) {
            printf("物品%d(w=%d,v=%d) ", i, weights[i - 1], values[i - 1]);
            j -= weights[i - 1];
        }
    }
    printf("\n");

    /* 打印 DP 表 */
    printf("\n  DP 表 (行=物品, 列=容量):\n       ");
    for (int jj = 0; jj <= W; jj++) printf("%3d", jj);
    printf("\n");
    for (int i = 0; i <= n; i++) {
        printf("  [%d]: ", i);
        for (int jj = 0; jj <= W; jj++) {
            printf("%3d", dp[i][jj]);
        }
        printf("\n");
    }
}

/* ================================================================
 * 案例 3: 零钱找零（Coin Change）
 *
 * 【问题】给定硬币面额 coins[] 和金额 amount，
 *        求凑出 amount 所需的最少硬币数。每种硬币可以无限使用。
 *
 * 【状态定义】dp[i] = 凑出金额 i 所需的最少硬币数
 *
 * 【状态转移】dp[i] = min(dp[i - coin] + 1) 对所有 coin
 *
 * 【边界】dp[0] = 0（凑出0元需要0枚硬币）
 *
 * 时间: O(amount * n)   空间: O(amount)
 * ================================================================ */

void coinChangeDP(int coins[], int numCoins, int amount) {
    int dp[amount + 1];

    /* 初始化为一个大值（表示不可达） */
    for (int i = 0; i <= amount; i++) dp[i] = amount + 1;
    dp[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int j = 0; j < numCoins; j++) {
            if (coins[j] <= i && dp[i - coins[j]] + 1 < dp[i]) {
                dp[i] = dp[i - coins[j]] + 1;
            }
        }
    }

    if (dp[amount] > amount) {
        printf("  无法凑出 %d\n", amount);
    } else {
        printf("  凑出 %d 最少需要 %d 枚硬币\n", amount, dp[amount]);
    }

    /* 打印 dp 数组 (部分) */
    printf("  dp[]: ");
    int limit = amount < 15 ? amount : 15;
    for (int i = 0; i <= limit; i++) {
        printf("%d ", dp[i] > amount ? -1 : dp[i]);
    }
    if (amount > 15) printf("... dp[%d]=%d", amount, dp[amount]);
    printf("\n");
}

/* ================================================================
 * 案例 4: 编辑距离（Edit Distance / Levenshtein Distance）
 *
 * 【问题】将字符串 A 变为字符串 B，允许三种操作:
 *        插入、删除、替换。求最少操作次数。
 *
 * 【状态定义】dp[i][j] = A 的前 i 个字符变为 B 的前 j 个字符的最少操作数
 *
 * 【状态转移】
 *   如果 A[i-1] == B[j-1]:  dp[i][j] = dp[i-1][j-1]   (不需要操作)
 *   否则: dp[i][j] = 1 + min(
 *     dp[i-1][j],     // 删除 A[i-1]
 *     dp[i][j-1],     // 在 A 中插入 B[j-1]
 *     dp[i-1][j-1]    // 替换 A[i-1] 为 B[j-1]
 *   )
 *
 * 【边界】dp[i][0] = i, dp[0][j] = j
 *
 * 时间: O(m*n)   空间: O(m*n)
 * ================================================================ */

void editDistance(const char *A, const char *B) {
    int m = strlen(A);
    int n = strlen(B);
    int dp[m + 1][n + 1];

    /* 边界 */
    for (int i = 0; i <= m; i++) dp[i][0] = i;
    for (int j = 0; j <= n; j++) dp[0][j] = j;

    /* 填表 */
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (A[i - 1] == B[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = 1 + min(min(dp[i - 1][j], dp[i][j - 1]), dp[i - 1][j - 1]);
            }
        }
    }

    printf("  \"%s\" -> \"%s\"\n", A, B);
    printf("  编辑距离: %d\n", dp[m][n]);

    /* 打印 DP 表 */
    printf("\n  DP 表:\n       ");
    printf("     ");
    for (int j = 0; j < n; j++) printf("  %c", B[j]);
    printf("\n     ");
    for (int j = 0; j <= n; j++) printf("%3d", dp[0][j]);
    printf("\n");
    for (int i = 1; i <= m; i++) {
        printf("  %c: ", A[i - 1]);
        for (int j = 0; j <= n; j++) {
            printf("%3d", dp[i][j]);
        }
        printf("\n");
    }
}

int main() {
    printf("============================================\n");
    printf("    动态规划 (Dynamic Programming) 演示\n");
    printf("============================================\n\n");

    /* --- 案例 1: 斐波那契 --- */
    printf("【案例 1: 斐波那契数列】\n");
    memset(memo, -1, sizeof(memo));
    printf("  F(10) = %d (记忆化递归)\n", fibMemo(10));
    printf("  F(10) = %d (递推)\n", fibDP(10));
    printf("  F(10) = %d (空间优化)\n", fibOptimized(10));
    printf("  朴素递归 F(5) 的调用树:\n");
    printf("           F(5)\n");
    printf("          /    \\\n");
    printf("       F(4)    F(3)       <- F(3) 被重复计算!\n");
    printf("      /   \\    /  \\\n");
    printf("   F(3)  F(2) F(2) F(1)\n");
    printf("   / \\\n");
    printf("  F(2) F(1)\n");

    /* --- 案例 2: 0-1 背包 --- */
    printf("\n【案例 2: 0-1 背包问题】\n");
    int weights[] = {2, 3, 4, 5};
    int values[]  = {3, 4, 5, 6};
    int n = 4, W = 8;
    printf("  物品: ");
    for (int i = 0; i < n; i++)
        printf("(w=%d,v=%d) ", weights[i], values[i]);
    printf("\n  背包容量: %d\n\n", W);
    knapsack01(weights, values, n, W);

    /* --- 案例 3: 零钱找零 --- */
    printf("\n【案例 3: 零钱找零】\n");
    int coins[] = {1, 5, 10, 25};
    printf("  硬币面额: 1, 5, 10, 25\n");
    coinChangeDP(coins, 4, 30);

    /* --- 案例 4: 编辑距离 --- */
    printf("\n【案例 4: 编辑距离】\n");
    editDistance("kitten", "sitting");

    return 0;
}
