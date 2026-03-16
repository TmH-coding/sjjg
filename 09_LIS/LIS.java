/*
 * ============================================================
 *  9. 最长递增子序列（Longest Increasing Subsequence, LIS）- Java 实现
 * ============================================================
 */

import java.util.Arrays;

public class LIS {

    /**
     * 方法一: 动态规划 O(n²)
     * dp[i] 表示以 arr[i] 结尾的 LIS 长度
     */
    public static int lisDp(int[] arr) {
        int n = arr.length;
        int[] dp = new int[n];
        Arrays.fill(dp, 1); // 每个元素自身长度为 1

        int maxLen = 1;
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (arr[j] < arr[i]) {
                    dp[i] = Math.max(dp[i], dp[j] + 1);
                }
            }
            maxLen = Math.max(maxLen, dp[i]);
        }

        System.out.println("dp[] = " + Arrays.toString(dp));
        return maxLen;
    }

    /**
     * 方法二: 贪心 + 二分查找 O(n log n)
     * tails[i] 存储长度为 i+1 的递增子序列的最小末尾元素
     */
    public static int lisBinary(int[] arr) {
        int n = arr.length;
        int[] tails = new int[n];
        int len = 0;

        for (int num : arr) {
            // 二分查找 tails 中第一个 >= num 的位置
            int lo = 0, hi = len;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (tails[mid] < num) lo = mid + 1;
                else hi = mid;
            }
            tails[lo] = num;
            if (lo == len) len++;
        }

        System.out.println("tails[] = " + Arrays.toString(Arrays.copyOf(tails, len)));
        return len;
    }

    public static void main(String[] args) {
        int[] arr = {10, 9, 2, 5, 3, 7, 101, 18};

        System.out.println("数组: " + Arrays.toString(arr));
        System.out.println();

        System.out.println("=== 方法一: 动态规划 O(n²) ===");
        int len1 = lisDp(arr);
        System.out.println("LIS 长度: " + len1);
        System.out.println();

        System.out.println("=== 方法二: 贪心+二分查找 O(n log n) ===");
        int len2 = lisBinary(arr);
        System.out.println("LIS 长度: " + len2);
    }
}
