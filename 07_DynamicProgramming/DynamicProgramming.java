/*
 * ============================================================
 *  7. 动态规划（Dynamic Programming）- Java 实现
 *     案例1: 斐波那契  案例2: 0-1背包  案例3: 零钱找零  案例4: 编辑距离
 * ============================================================
 */

import java.util.Arrays;

public class DynamicProgramming {

    /* ==================== 案例 1: 斐波那契 ==================== */

    /** 记忆化递归 (自顶向下) */
    private static long[] memo = new long[100];
    static { Arrays.fill(memo, -1); }

    public static long fibMemo(int n) {
        if (n <= 1) return n;
        if (memo[n] != -1) return memo[n];
        memo[n] = fibMemo(n - 1) + fibMemo(n - 2);
        return memo[n];
    }

    /** 递推 (自底向上) */
    public static long fibDP(int n) {
        if (n <= 1) return n;
        long[] dp = new long[n + 1];
        dp[0] = 0; dp[1] = 1;
        for (int i = 2; i <= n; i++) {
            dp[i] = dp[i - 1] + dp[i - 2];
        }
        return dp[n];
    }

    /** 空间优化 O(1) */
    public static long fibOptimized(int n) {
        if (n <= 1) return n;
        long prev2 = 0, prev1 = 1;
        for (int i = 2; i <= n; i++) {
            long curr = prev1 + prev2;
            prev2 = prev1;
            prev1 = curr;
        }
        return prev1;
    }

    /* ==================== 案例 2: 0-1 背包 ==================== */

    /**
     * 0-1 背包: 每个物品选或不选
     * dp[i][j] = 前 i 个物品, 容量 j 时的最大价值
     *
     * 转移: dp[i][j] = max(dp[i-1][j], dp[i-1][j-w[i]] + v[i])
     */
    public static void knapsack01(int[] weights, int[] values, int W) {
        int n = weights.length;
        int[][] dp = new int[n + 1][W + 1];

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= W; j++) {
                dp[i][j] = dp[i - 1][j]; // 不选
                if (j >= weights[i - 1]) {
                    dp[i][j] = Math.max(dp[i][j],
                            dp[i - 1][j - weights[i - 1]] + values[i - 1]);
                }
            }
        }

        System.out.println("  最大价值: " + dp[n][W]);

        // 回溯选择的物品
        System.out.print("  选择的物品: ");
        int j = W;
        for (int i = n; i >= 1; i--) {
            if (dp[i][j] != dp[i - 1][j]) {
                System.out.printf("物品%d(w=%d,v=%d) ", i, weights[i-1], values[i-1]);
                j -= weights[i - 1];
            }
        }
        System.out.println();

        // 打印 DP 表
        System.out.println("\n  DP 表:");
        System.out.print("       ");
        for (int jj = 0; jj <= W; jj++) System.out.printf("%3d", jj);
        System.out.println();
        for (int i = 0; i <= n; i++) {
            System.out.printf("  [%d]: ", i);
            for (int jj = 0; jj <= W; jj++) System.out.printf("%3d", dp[i][jj]);
            System.out.println();
        }
    }

    /* ==================== 案例 3: 零钱找零 ==================== */

    /**
     * 零钱找零: 用最少硬币凑出 amount
     * dp[i] = 凑出金额 i 所需最少硬币数
     * dp[i] = min(dp[i - coin] + 1) for each coin
     */
    public static int coinChange(int[] coins, int amount) {
        int[] dp = new int[amount + 1];
        Arrays.fill(dp, amount + 1);
        dp[0] = 0;

        for (int i = 1; i <= amount; i++) {
            for (int coin : coins) {
                if (coin <= i && dp[i - coin] + 1 < dp[i]) {
                    dp[i] = dp[i - coin] + 1;
                }
            }
        }

        // 打印部分 dp 数组
        System.out.print("  dp[]: ");
        int limit = Math.min(amount, 15);
        for (int i = 0; i <= limit; i++) {
            System.out.print((dp[i] > amount ? -1 : dp[i]) + " ");
        }
        if (amount > 15) System.out.printf("... dp[%d]=%d", amount, dp[amount]);
        System.out.println();

        return dp[amount] > amount ? -1 : dp[amount];
    }

    /* ==================== 案例 4: 编辑距离 ==================== */

    /**
     * 编辑距离: A -> B 的最少操作数 (插入/删除/替换)
     * dp[i][j] = A 前 i 个字符 -> B 前 j 个字符的最少操作数
     *
     * 转移:
     *   A[i-1]==B[j-1]: dp[i][j] = dp[i-1][j-1]
     *   否则: dp[i][j] = 1 + min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1])
     */
    public static int editDistance(String A, String B) {
        int m = A.length(), n = B.length();
        int[][] dp = new int[m + 1][n + 1];

        for (int i = 0; i <= m; i++) dp[i][0] = i;
        for (int j = 0; j <= n; j++) dp[0][j] = j;

        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (A.charAt(i - 1) == B.charAt(j - 1)) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = 1 + Math.min(Math.min(dp[i - 1][j], dp[i][j - 1]),
                                              dp[i - 1][j - 1]);
                }
            }
        }

        System.out.printf("  \"%s\" -> \"%s\"%n", A, B);
        System.out.println("  编辑距离: " + dp[m][n]);

        // 打印 DP 表
        System.out.print("\n  DP表:      ");
        for (int j = 0; j < n; j++) System.out.printf("  %c", B.charAt(j));
        System.out.print("\n        ");
        for (int j = 0; j <= n; j++) System.out.printf("%3d", dp[0][j]);
        System.out.println();
        for (int i = 1; i <= m; i++) {
            System.out.printf("  %c:  ", A.charAt(i - 1));
            for (int j = 0; j <= n; j++) System.out.printf("%3d", dp[i][j]);
            System.out.println();
        }

        return dp[m][n];
    }

    /* ==================== 主函数 ==================== */

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("    动态规划 (Java)");
        System.out.println("============================================\n");

        // 案例 1: 斐波那契
        System.out.println("【案例 1: 斐波那契数列】");
        System.out.println("  F(10) = " + fibMemo(10) + " (记忆化)");
        System.out.println("  F(10) = " + fibDP(10)  + " (递推)");
        System.out.println("  F(10) = " + fibOptimized(10) + " (空间优化)");

        // 案例 2: 0-1 背包
        System.out.println("\n【案例 2: 0-1 背包问题】");
        int[] weights = {2, 3, 4, 5};
        int[] values  = {3, 4, 5, 6};
        int W = 8;
        System.out.print("  物品: ");
        for (int i = 0; i < weights.length; i++)
            System.out.printf("(w=%d,v=%d) ", weights[i], values[i]);
        System.out.println("\n  背包容量: " + W + "\n");
        knapsack01(weights, values, W);

        // 案例 3: 零钱找零
        System.out.println("\n【案例 3: 零钱找零】");
        int[] coins = {1, 5, 10, 25};
        System.out.println("  硬币: " + Arrays.toString(coins));
        int result = coinChange(coins, 30);
        System.out.println("  凑出 30 最少需要 " + result + " 枚硬币");

        // 案例 4: 编辑距离
        System.out.println("\n【案例 4: 编辑距离】");
        editDistance("kitten", "sitting");
    }
}
