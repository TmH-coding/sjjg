/*
 * ============================================================
 *  23. 单调栈（Monotonic Stack）
 * ============================================================
 *
 * 【定义】
 *   单调栈是一种特殊的栈，栈中的元素始终保持单调递增或单调递减。
 *   当新元素破坏单调性时，弹出栈顶元素直到恢复单调性。
 *
 * 【典型应用】
 *   - 下一个更大元素（Next Greater Element）
 *   - 下一个更小元素
 *   - 柱状图中最大矩形面积
 *   - 接雨水问题
 *   - 股票跨度问题
 *
 * 【核心思想】
 *   遍历数组时，利用栈维护一个有序的"候选集"。
 *   当新元素能解决栈中某些元素的问题时，弹出并记录答案。
 *
 *   例如"下一个更大元素":
 *   从右往左遍历，维护单调递减栈。
 *   对于每个元素，弹出栈中所有比它小的（它们不可能是任何元素的"下一个更大"）。
 *   栈顶就是当前元素的"下一个更大元素"。
 *
 * 【时间复杂度】O(n) —— 每个元素最多入栈出栈各一次
 *
 * 案例1: 下一个更大元素 (Next Greater Element)
 * 案例2: 柱状图最大矩形 (Largest Rectangle in Histogram)
 * 案例3: 每日温度 (Daily Temperatures)
 */

#include <stdio.h>
#include <string.h>

#define MAXN 1000

/* ================================================================
 * 案例 1: 下一个更大元素（Next Greater Element）
 *
 * 对于数组中的每个元素，找到它右边第一个比它大的元素。
 *
 * 方法: 从右到左遍历，维护单调递减栈（栈底到栈顶递减）
 *
 * 示例: [4, 5, 2, 10, 8]
 *   10 的下一个更大元素: -1 (没有)
 *   8  -> -1
 *   2  -> 10
 *   5  -> 10
 *   4  -> 5
 * ================================================================ */
void nextGreaterElement(int arr[], int n, int result[]) {
    int stack[MAXN];
    int top = -1;

    /* 从右到左遍历 */
    for (int i = n - 1; i >= 0; i--) {
        /* 弹出所有比当前元素小或等于的（它们不可能是答案） */
        while (top >= 0 && stack[top] <= arr[i]) {
            top--;
        }

        result[i] = (top >= 0) ? stack[top] : -1;

        /* 当前元素入栈 */
        stack[++top] = arr[i];
    }
}

/* ================================================================
 * 案例 2: 柱状图中最大矩形面积（Largest Rectangle in Histogram）
 *
 * 给定柱状图的高度数组，求最大矩形面积。
 *
 * 思想: 对每个柱子，找到它左边和右边第一个比它矮的柱子，
 *       宽度 = right_smaller - left_smaller - 1
 *       面积 = 高度 × 宽度
 *
 * 使用单调递增栈: 栈中存储下标，对应高度递增。
 * ================================================================ */
int largestRectangle(int heights[], int n) {
    int stack[MAXN];
    int top = -1;
    int maxArea = 0;

    for (int i = 0; i <= n; i++) {
        int curHeight = (i == n) ? 0 : heights[i]; /* 末尾加一个0，确保清空栈 */

        while (top >= 0 && heights[stack[top]] > curHeight) {
            int height = heights[stack[top--]];
            int width = (top >= 0) ? (i - stack[top] - 1) : i;
            int area = height * width;
            if (area > maxArea) maxArea = area;
        }
        stack[++top] = i;
    }

    return maxArea;
}

/* ================================================================
 * 案例 3: 每日温度（Daily Temperatures）
 *
 * 给定每日温度数组，对于每一天，求需要等几天才能等到更高温度。
 *
 * 方法: 单调递减栈，栈中存下标。
 *       当遇到更高温度时，弹出栈中元素并计算等待天数。
 * ================================================================ */
void dailyTemperatures(int temps[], int n, int result[]) {
    int stack[MAXN];
    int top = -1;

    memset(result, 0, n * sizeof(int));

    for (int i = 0; i < n; i++) {
        /* 当前温度比栈顶高，栈顶找到了"更高温度" */
        while (top >= 0 && temps[i] > temps[stack[top]]) {
            int idx = stack[top--];
            result[idx] = i - idx;
        }
        stack[++top] = i;
    }
}

void printArray(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) printf("%d%s", arr[i], i < n-1 ? ", " : "");
    printf("]\n");
}

int main() {
    printf("============================================\n");
    printf("  单调栈 (Monotonic Stack)\n");
    printf("============================================\n\n");

    /* --- 案例 1: 下一个更大元素 --- */
    printf("【案例 1: 下一个更大元素】\n");
    int arr1[] = {4, 5, 2, 10, 8};
    int n1 = 5, res1[5];
    printf("  输入: "); printArray(arr1, n1);
    nextGreaterElement(arr1, n1, res1);
    printf("  输出: "); printArray(res1, n1);
    printf("  解释: 4->5, 5->10, 2->10, 10->-1, 8->-1\n");

    /* --- 案例 2: 柱状图最大矩形 --- */
    printf("\n【案例 2: 柱状图最大矩形面积】\n");
    int heights[] = {2, 1, 5, 6, 2, 3};
    int nh = 6;
    printf("  柱高: "); printArray(heights, nh);
    int maxArea = largestRectangle(heights, nh);
    printf("  最大矩形面积: %d\n", maxArea);
    printf("  (高度5和6形成的矩形: 5*2=10)\n");

    /* --- 案例 3: 每日温度 --- */
    printf("\n【案例 3: 每日温度】\n");
    int temps[] = {73, 74, 75, 71, 69, 72, 76, 73};
    int nt = 8, res3[8];
    printf("  温度: "); printArray(temps, nt);
    dailyTemperatures(temps, nt, res3);
    printf("  等待: "); printArray(res3, nt);
    printf("  解释: 73等1天到74, 74等1天到75, 75等4天到76...\n");

    return 0;
}
