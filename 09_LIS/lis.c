/*
 * ============================================================
 *  9. 最长递增子序列（Longest Increasing Subsequence, LIS）
 * ============================================================
 *
 * 【问题描述】
 *   给定一个无序的整数数组，找到其中最长严格递增子序列的长度。
 *   子序列不要求连续，但要求保持原来的相对顺序。
 *
 *   例如: arr = {10, 9, 2, 5, 3, 7, 101, 18}
 *   LIS = {2, 3, 7, 101} 或 {2, 5, 7, 101}，长度为 4
 *
 * 【方法一 —— 动态规划 O(n²)】
 *   定义 dp[i] 表示以 arr[i] 结尾的 LIS 长度。
 *   dp[i] = max(dp[j] + 1)，其中 j < i 且 arr[j] < arr[i]
 *   初始值: dp[i] = 1（每个元素自身构成长度为 1 的递增子序列）
 *
 * 【方法二 —— 贪心 + 二分查找 O(n log n)】
 *   维护一个数组 tails[]，tails[i] 存储长度为 i+1 的递增子序列的最小末尾元素。
 *   遍历每个元素:
 *     - 如果大于 tails 的最后一个元素，追加到末尾
 *     - 否则用二分查找找到 tails 中第一个 >= 它的位置并替换
 *   最终 tails 的长度即为 LIS 长度。
 *
 * 【时间复杂度】方法一: O(n²)   方法二: O(n log n)
 */

#include <stdio.h>

/* ========================== 方法一: DP O(n²) ========================== */

int lis_dp(int arr[], int n) {
    int dp[n];
    int maxLen = 1;

    /* 初始化: 每个元素自身至少构成长度为 1 的 LIS */
    for (int i = 0; i < n; i++) {
        dp[i] = 1;
    }

    /* 对于每个位置 i，检查它前面所有比它小的元素 */
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (arr[j] < arr[i] && dp[j] + 1 > dp[i]) {
                dp[i] = dp[j] + 1;
            }
        }
        if (dp[i] > maxLen) {
            maxLen = dp[i];
        }
    }

    /* 打印 dp 数组 */
    printf("dp[] = ");
    for (int i = 0; i < n; i++) printf("%d ", dp[i]);
    printf("\n");

    return maxLen;
}

/* ======================== 方法二: 贪心+二分 O(n log n) ======================== */

/* 二分查找: 在 tails[0..len-1] 中找第一个 >= target 的位置 */
int lowerBound(int tails[], int len, int target) {
    int lo = 0, hi = len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (tails[mid] < target)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo;
}

int lis_binary(int arr[], int n) {
    int tails[n];
    int len = 0; /* tails 的当前有效长度 */

    for (int i = 0; i < n; i++) {
        int pos = lowerBound(tails, len, arr[i]);
        tails[pos] = arr[i];
        if (pos == len) {
            len++; /* 扩展了 tails 长度 */
        }
    }

    /* 打印 tails 数组（注意: tails 不一定是实际的 LIS） */
    printf("tails[] = ");
    for (int i = 0; i < len; i++) printf("%d ", tails[i]);
    printf("\n");

    return len;
}

int main() {
    int arr[] = {10, 9, 2, 5, 3, 7, 101, 18};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("数组: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n\n");

    printf("=== 方法一: 动态规划 O(n²) ===\n");
    int len1 = lis_dp(arr, n);
    printf("LIS 长度: %d\n\n", len1);

    printf("=== 方法二: 贪心+二分查找 O(n log n) ===\n");
    int len2 = lis_binary(arr, n);
    printf("LIS 长度: %d\n", len2);

    return 0;
}
