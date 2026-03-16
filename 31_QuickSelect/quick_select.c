/*
 * ============================================================
 *  31. 快速选择算法（Quick Select）—— 第 K 大/小元素
 * ============================================================
 *
 * 【问题】在无序数组中找第 K 小（或第 K 大）的元素。
 *
 * 【思路】基于快速排序的 partition:
 *   1. 选 pivot，分区后 pivot 在位置 p
 *   2. 如果 p == k-1，pivot 就是第 k 小
 *   3. 如果 p > k-1，答案在左半部分
 *   4. 如果 p < k-1，答案在右半部分
 *   5. 只需递归一半！
 *
 * 【vs 排序后取第K个】
 *   排序: O(n log n)
 *   Quick Select: 平均 O(n)，最坏 O(n²)
 *   随机化版本期望 O(n)
 *
 * 时间: 平均 O(n)  最坏 O(n²)
 * 空间: O(1) 原地
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

/* Lomuto 分区 */
int partition(int arr[], int left, int right) {
    int pivot = arr[right];
    int i = left;
    for (int j = left; j < right; j++) {
        if (arr[j] <= pivot) {
            swap(&arr[i], &arr[j]);
            i++;
        }
    }
    swap(&arr[i], &arr[right]);
    return i;
}

/* 随机化分区 */
int randomPartition(int arr[], int left, int right) {
    int r = left + rand() % (right - left + 1);
    swap(&arr[r], &arr[right]);
    return partition(arr, left, right);
}

/**
 * 快速选择: 找第 k 小的元素 (k 从 1 开始)
 */
int quickSelect(int arr[], int left, int right, int k) {
    if (left == right) return arr[left];

    int pivotIdx = randomPartition(arr, left, right);

    if (pivotIdx == k - 1) {
        return arr[pivotIdx];       /* 找到 */
    } else if (pivotIdx > k - 1) {
        return quickSelect(arr, left, pivotIdx - 1, k);  /* 在左半找 */
    } else {
        return quickSelect(arr, pivotIdx + 1, right, k);  /* 在右半找 */
    }
}

int main() {
    printf("============================================\n");
    printf("  快速选择 (Quick Select)\n");
    printf("============================================\n\n");

    srand(time(NULL));
    int arr[] = {7, 10, 4, 3, 20, 15, 8, 1};
    int n = 8;

    printf("数组: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n\n");

    for (int k = 1; k <= n; k++) {
        int copy[8];
        for (int i = 0; i < n; i++) copy[i] = arr[i];
        int result = quickSelect(copy, 0, n - 1, k);
        printf("  第 %d 小的元素: %d\n", k, result);
    }

    printf("\n第 K 大 = 第 (n-K+1) 小:\n");
    int copy2[8];
    for (int i = 0; i < n; i++) copy2[i] = arr[i];
    printf("  第 1 大(最大): %d\n", quickSelect(copy2, 0, n-1, n));
    for (int i = 0; i < n; i++) copy2[i] = arr[i];
    printf("  第 3 大: %d\n", quickSelect(copy2, 0, n-1, n-2));

    return 0;
}
