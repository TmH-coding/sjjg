/*
 * ============================================================
 *  8. 最长公共子序列（Longest Common Subsequence, LCS）- Java 实现
 * ============================================================
 */

public class LCS {

    /**
     * 计算两个字符串的最长公共子序列长度，并返回 dp 表
     *
     * @param X 字符串 X
     * @param Y 字符串 Y
     * @return dp 表，dp[i][j] 表示 X 前 i 个字符与 Y 前 j 个字符的 LCS 长度
     */
    public static int[][] lcsTable(String X, String Y) {
        int m = X.length();
        int n = Y.length();
        int[][] dp = new int[m + 1][n + 1];

        // 边界: dp[0][j] = dp[i][0] = 0 (Java 数组默认初始化为 0)

        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (X.charAt(i - 1) == Y.charAt(j - 1)) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                } else {
                    dp[i][j] = Math.max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }
        return dp;
    }

    /**
     * 根据 dp 表回溯出一个 LCS 字符串
     */
    public static String buildLCS(int[][] dp, String X, String Y) {
        StringBuilder sb = new StringBuilder();
        int i = X.length(), j = Y.length();

        while (i > 0 && j > 0) {
            if (X.charAt(i - 1) == Y.charAt(j - 1)) {
                sb.append(X.charAt(i - 1));
                i--;
                j--;
            } else if (dp[i - 1][j] >= dp[i][j - 1]) {
                i--;
            } else {
                j--;
            }
        }
        return sb.reverse().toString();
    }

    public static void main(String[] args) {
        String X = "ABCBDAB";
        String Y = "BDCAB";

        int[][] dp = lcsTable(X, Y);
        int lcsLen = dp[X.length()][Y.length()];
        String lcs = buildLCS(dp, X, Y);

        System.out.println("字符串 X: " + X);
        System.out.println("字符串 Y: " + Y);
        System.out.println("最长公共子序列长度: " + lcsLen);
        System.out.println("一个最长公共子序列: " + lcs);

        // 打印 dp 表
        System.out.println("\nDP 表:");
        System.out.printf("      ");
        for (int j = 0; j < Y.length(); j++) {
            System.out.printf(" %c ", Y.charAt(j));
        }
        System.out.println();

        for (int i = 0; i <= X.length(); i++) {
            if (i == 0) System.out.print("  ");
            else System.out.printf("%c ", X.charAt(i - 1));
            for (int j = 0; j <= Y.length(); j++) {
                System.out.printf("%2d ", dp[i][j]);
            }
            System.out.println();
        }
    }
}
