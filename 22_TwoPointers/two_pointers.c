/*
 * ============================================================
 *  22. 双指针与滑动窗口（Two Pointers & Sliding Window）
 * ============================================================
 *
 * 【双指针技巧】
 *   使用两个指针在数组/链表上移动，减少暴力搜索的时间复杂度。
 *   常见模式:
 *   - 对撞指针: 两端向中间移动（有序数组两数之和）
 *   - 快慢指针: 两个指针同向不同速（链表环检测）
 *   - 滑动窗口: 维护一个窗口区间（子串/子数组问题）
 *
 * 【滑动窗口】
 *   维护一个"窗口" [left, right]，通过移动 left 和 right 来
 *   在 O(n) 时间内解决子数组/子串问题。
 *
 *   模板:
 *     left = 0;
 *     for (right = 0; right < n; right++) {
 *         // 扩展窗口: 加入 arr[right]
 *         while (窗口不满足条件) {
 *             // 收缩窗口: 移除 arr[left]
 *             left++;
 *         }
 *         // 更新答案
 *     }
 *
 * 案例1: 有序数组两数之和 (对撞指针)
 * 案例2: 最长无重复字符子串 (滑动窗口)
 * 案例3: 和 >= target 的最短子数组 (滑动窗口)
 */

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

int min(int a, int b) { return a < b ? a : b; }
int max(int a, int b) { return a > b ? a : b; }

/* ================================================================
 * 案例 1: 有序数组两数之和（Two Sum II）
 *
 * 给定有序数组和目标值，找两个数使它们的和等于目标值。
 *
 * 对撞指针: 一个从头，一个从尾，向中间移动。
 * - sum < target: 左指针右移（增大和）
 * - sum > target: 右指针左移（减小和）
 * - sum == target: 找到
 *
 * 时间: O(n)   空间: O(1)
 * ================================================================ */
void twoSum(int arr[], int n, int target) {
    int left = 0, right = n - 1;

    printf("  目标: %d\n  过程: ", target);
    while (left < right) {
        int sum = arr[left] + arr[right];
        printf("arr[%d]+arr[%d]=%d+%d=%d ", left, right, arr[left], arr[right], sum);

        if (sum == target) {
            printf("\n  找到: arr[%d]=%d + arr[%d]=%d = %d\n",
                   left, arr[left], right, arr[right], target);
            return;
        } else if (sum < target) {
            left++;   /* 和太小，移动左指针 */
            printf("< 目标, left++\n         ");
        } else {
            right--;  /* 和太大，移动右指针 */
            printf("> 目标, right--\n         ");
        }
    }
    printf("\n  未找到\n");
}

/* ================================================================
 * 案例 2: 最长无重复字符子串（Longest Substring Without Repeating Characters）
 *
 * 滑动窗口: 维护一个无重复字符的窗口 [left, right]
 * 当出现重复字符时，收缩左边界直到窗口内无重复。
 *
 * 时间: O(n)   空间: O(字符集大小)
 * ================================================================ */
int longestSubstringNoRepeat(const char *s) {
    int n = strlen(s);
    int charIndex[128]; /* 记录每个字符上次出现的位置 */
    memset(charIndex, -1, sizeof(charIndex));

    int maxLen = 0;
    int left = 0;
    int bestLeft = 0;

    for (int right = 0; right < n; right++) {
        /* 如果当前字符在窗口内出现过，收缩左边界 */
        if (charIndex[(int)s[right]] >= left) {
            left = charIndex[(int)s[right]] + 1;
        }
        charIndex[(int)s[right]] = right;

        if (right - left + 1 > maxLen) {
            maxLen = right - left + 1;
            bestLeft = left;
        }
    }

    printf("  最长无重复子串: \"");
    for (int i = bestLeft; i < bestLeft + maxLen; i++) printf("%c", s[i]);
    printf("\" (长度 %d)\n", maxLen);

    return maxLen;
}

/* ================================================================
 * 案例 3: 和 >= target 的最短子数组（Minimum Size Subarray Sum）
 *
 * 滑动窗口: 扩展右边界增加和，当和 >= target 时，收缩左边界求最短长度。
 *
 * 时间: O(n)   空间: O(1)
 * ================================================================ */
int minSubarrayLen(int arr[], int n, int target) {
    int left = 0, sum = 0;
    int minLen = n + 1; /* 初始化为不可能的大值 */
    int bestLeft = -1;

    for (int right = 0; right < n; right++) {
        sum += arr[right]; /* 扩展窗口 */

        /* 当和 >= target，尝试收缩 */
        while (sum >= target) {
            if (right - left + 1 < minLen) {
                minLen = right - left + 1;
                bestLeft = left;
            }
            sum -= arr[left]; /* 收缩窗口 */
            left++;
        }
    }

    if (minLen > n) {
        printf("  不存在满足条件的子数组\n");
        return 0;
    }

    printf("  和 >= %d 的最短子数组: [", target);
    for (int i = bestLeft; i < bestLeft + minLen; i++) {
        printf("%d%s", arr[i], i < bestLeft + minLen - 1 ? ", " : "");
    }
    printf("] (长度 %d)\n", minLen);
    return minLen;
}

int main() {
    printf("============================================\n");
    printf("  双指针 & 滑动窗口\n");
    printf("============================================\n\n");

    /* --- 案例 1: 两数之和 --- */
    printf("【案例 1: 有序数组两数之和 (对撞指针)】\n");
    int arr1[] = {2, 7, 11, 15, 19, 25};
    int n1 = sizeof(arr1) / sizeof(arr1[0]);
    printf("  数组: "); for (int i = 0; i < n1; i++) printf("%d ", arr1[i]); printf("\n");
    twoSum(arr1, n1, 26);

    /* --- 案例 2: 最长无重复子串 --- */
    printf("\n【案例 2: 最长无重复字符子串 (滑动窗口)】\n");
    printf("  字符串: \"abcabcbb\"\n");
    longestSubstringNoRepeat("abcabcbb");
    printf("  字符串: \"pwwkew\"\n");
    longestSubstringNoRepeat("pwwkew");

    /* --- 案例 3: 最短子数组和 --- */
    printf("\n【案例 3: 和 >= target 的最短子数组 (滑动窗口)】\n");
    int arr3[] = {2, 3, 1, 2, 4, 3};
    int n3 = sizeof(arr3) / sizeof(arr3[0]);
    printf("  数组: "); for (int i = 0; i < n3; i++) printf("%d ", arr3[i]); printf("\n");
    minSubarrayLen(arr3, n3, 7);

    return 0;
}
