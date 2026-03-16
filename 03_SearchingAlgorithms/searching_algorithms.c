/*
 * ============================================================
 *  3. 搜索算法（Searching Algorithms）
 *     - 线性搜索（Linear Search）
 *     - 二分查找（Binary Search）
 * ============================================================
 *
 * ===================== 线性搜索 =====================
 *
 * 【原理】
 *   从头到尾逐个检查每个元素，直到找到目标或遍历完整个数组。
 *
 * 【特点】
 *   - 不要求数组有序
 *   - 实现简单
 *   - 时间复杂度: O(n)
 *   - 适用于小规模数据或无序数据
 *
 * ===================== 二分查找 =====================
 *
 * 【原理】
 *   在有序数组中，每次取中间元素与目标比较:
 *   - 相等: 找到了
 *   - 目标 < 中间: 在左半部分继续找
 *   - 目标 > 中间: 在右半部分继续找
 *   每次排除一半元素。
 *
 * 【前提条件】数组必须有序！
 *
 * 【特点】
 *   - 时间复杂度: O(log n) —— 非常高效
 *   - 每次将搜索范围缩小一半
 *   - 适用于大规模有序数据
 *
 * 【二分查找的变体】
 *   - 查找第一个等于目标的位置 (lower_bound)
 *   - 查找最后一个等于目标的位置 (upper_bound)
 *   - 查找第一个大于等于目标的位置
 *
 * ┌──────────┬──────────────┬──────────────┐
 * │          │ 线性搜索      │ 二分查找      │
 * ├──────────┼──────────────┼──────────────┤
 * │ 时间复杂度│ O(n)         │ O(log n)     │
 * │ 前提条件  │ 无           │ 数组必须有序  │
 * │ 适用场景  │ 小规模/无序  │ 大规模有序    │
 * └──────────┴──────────────┴──────────────┘
 */

#include <stdio.h>

/* ==================== 线性搜索 ==================== */

/**
 * 线性搜索: 逐个检查每个元素
 * @return 目标的索引，未找到返回 -1
 */
int linearSearch(int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1; /* 未找到 */
}

/* ==================== 二分查找 (迭代版) ==================== */

/**
 * 二分查找: 每次排除一半
 * 前提: 数组必须升序排列
 * @return 目标的索引，未找到返回 -1
 */
int binarySearch(int arr[], int n, int target) {
    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2; /* 防止溢出 */

        if (arr[mid] == target) {
            return mid;           /* 找到目标 */
        } else if (arr[mid] < target) {
            left = mid + 1;       /* 目标在右半部分 */
        } else {
            right = mid - 1;      /* 目标在左半部分 */
        }
    }
    return -1; /* 未找到 */
}

/* ==================== 二分查找 (递归版) ==================== */

int binarySearchRecursive(int arr[], int left, int right, int target) {
    if (left > right) return -1;

    int mid = left + (right - left) / 2;

    if (arr[mid] == target)       return mid;
    else if (arr[mid] < target)   return binarySearchRecursive(arr, mid + 1, right, target);
    else                          return binarySearchRecursive(arr, left, mid - 1, target);
}

/* ==================== 二分查找变体: 查找第一个 >= target 的位置 ==================== */

/**
 * lower_bound: 查找第一个 >= target 的位置
 * 如果所有元素都 < target，返回 n
 */
int lowerBound(int arr[], int n, int target) {
    int left = 0, right = n;

    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] < target)
            left = mid + 1;
        else
            right = mid;
    }
    return left;
}

/* ==================== 二分查找变体: 查找最后一个 <= target 的位置 ==================== */

/**
 * upper_bound: 查找最后一个 <= target 的位置
 * 如果所有元素都 > target，返回 -1
 */
int upperBound(int arr[], int n, int target) {
    int left = 0, right = n;

    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] <= target)
            left = mid + 1;
        else
            right = mid;
    }
    return left - 1;
}

int main() {
    printf("============================================\n");
    printf("      搜索算法演示\n");
    printf("============================================\n\n");

    /* --- 线性搜索 --- */
    printf("【线性搜索 (Linear Search)】\n");
    int arr1[] = {64, 34, 25, 12, 22, 11, 90};
    int n1 = sizeof(arr1) / sizeof(arr1[0]);
    printf("  数组(无序): ");
    for (int i = 0; i < n1; i++) printf("%d ", arr1[i]);
    printf("\n");

    int target1 = 22;
    int idx1 = linearSearch(arr1, n1, target1);
    printf("  搜索 %d: %s (索引 %d)\n", target1,
           idx1 != -1 ? "找到" : "未找到", idx1);

    target1 = 100;
    idx1 = linearSearch(arr1, n1, target1);
    printf("  搜索 %d: %s\n\n", target1,
           idx1 != -1 ? "找到" : "未找到");

    /* --- 二分查找 --- */
    printf("【二分查找 (Binary Search)】\n");
    int arr2[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int n2 = sizeof(arr2) / sizeof(arr2[0]);
    printf("  数组(有序): ");
    for (int i = 0; i < n2; i++) printf("%d ", arr2[i]);
    printf("\n");

    int target2 = 23;
    int idx2 = binarySearch(arr2, n2, target2);
    printf("  迭代法搜索 %d: 索引 %d\n", target2, idx2);

    idx2 = binarySearchRecursive(arr2, 0, n2 - 1, target2);
    printf("  递归法搜索 %d: 索引 %d\n", target2, idx2);

    /* 演示二分查找过程 */
    printf("\n  二分查找 %d 的过程:\n", target2);
    printf("    [2  5  8  12  16  23  38  56  72  91]\n");
    printf("     L              M                  R    mid=16 < 23, 往右\n");
    printf("                        L       M      R    mid=56 > 23, 往左\n");
    printf("                        L   M   R           mid=23 == 23, 找到!\n");

    /* --- 二分查找变体 --- */
    printf("\n【二分查找变体】\n");
    int arr3[] = {1, 3, 3, 3, 5, 7, 9};
    int n3 = sizeof(arr3) / sizeof(arr3[0]);
    printf("  数组: ");
    for (int i = 0; i < n3; i++) printf("%d ", arr3[i]);
    printf("\n");

    printf("  第一个 >= 3 的位置 (lower_bound): %d\n", lowerBound(arr3, n3, 3));
    printf("  最后一个 <= 3 的位置 (upper_bound): %d\n", upperBound(arr3, n3, 3));
    printf("  第一个 >= 4 的位置 (lower_bound): %d\n", lowerBound(arr3, n3, 4));

    return 0;
}
