/*
 * ============================================================
 *  1. 分治算法（Divide and Conquer）
 * ============================================================
 *
 * 【核心思想】
 *   将一个规模为 N 的问题分解为 K 个规模较小的子问题，
 *   这些子问题互相独立且与原问题结构相同。
 *   递归地解决这些子问题，然后将各子问题的解合并得到原问题的解。
 *
 * 【三个步骤】
 *   ┌─────────────────────────────────────────────┐
 *   │  1. 分解 (Divide)  : 将问题分成若干子问题     │
 *   │  2. 解决 (Conquer) : 递归求解子问题           │
 *   │  3. 合并 (Combine) : 将子问题的解合并         │
 *   └─────────────────────────────────────────────┘
 *
 * 【经典应用】
 *   - 归并排序 (Merge Sort)
 *   - 快速排序 (Quick Sort)
 *   - 二分查找 (Binary Search)
 *   - 最大子数组和 (Maximum Subarray)
 *   - 大整数乘法 (Karatsuba)
 *   - 矩阵乘法 (Strassen)
 *
 * 【本文件演示三个经典案例】
 *   案例1: 归并排序        —— 分治排序的典范
 *   案例2: 最大子数组和     —— 分治求解优化问题
 *   案例3: 幂运算(快速幂)   —— 分治减少计算量
 */

#include <stdio.h>
#include <limits.h>

/* ================================================================
 * 案例 1: 归并排序（Merge Sort）
 *
 * 分解: 将数组从中间一分为二
 * 解决: 递归排序左半部分和右半部分
 * 合并: 将两个有序子数组合并为一个有序数组
 *
 * 时间复杂度: O(n log n)   空间复杂度: O(n)
 * ================================================================ */

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;  /* 左半部分长度 */
    int n2 = right - mid;     /* 右半部分长度 */

    /* 创建临时数组 */
    int L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    /* 合并两个有序数组 */
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    /* 复制剩余元素 */
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(int arr[], int left, int right) {
    if (left >= right) return; /* 基本情况: 只有一个元素 */

    int mid = left + (right - left) / 2;

    /* 分解 + 解决 */
    mergeSort(arr, left, mid);      /* 递归排序左半部分 */
    mergeSort(arr, mid + 1, right); /* 递归排序右半部分 */

    /* 合并 */
    merge(arr, left, mid, right);
}

/* ================================================================
 * 案例 2: 最大子数组和（Maximum Subarray Sum）
 *
 * 问题: 给定整数数组，找连续子数组的最大和
 *
 * 分解: 将数组一分为二
 * 解决: 最大子数组要么在左半部分、右半部分、或跨越中间
 * 合并: 取三者的最大值
 *
 * 时间复杂度: O(n log n)
 * ================================================================ */

int max(int a, int b) {
    return a > b ? a : b;
}

/* 计算跨越中间的最大子数组和 */
int maxCrossingSum(int arr[], int left, int mid, int right) {
    /* 从 mid 向左扫描，找最大前缀和 */
    int leftSum = INT_MIN;
    int sum = 0;
    for (int i = mid; i >= left; i--) {
        sum += arr[i];
        if (sum > leftSum) leftSum = sum;
    }

    /* 从 mid+1 向右扫描，找最大前缀和 */
    int rightSum = INT_MIN;
    sum = 0;
    for (int i = mid + 1; i <= right; i++) {
        sum += arr[i];
        if (sum > rightSum) rightSum = sum;
    }

    return leftSum + rightSum;
}

int maxSubarraySum(int arr[], int left, int right) {
    /* 基本情况: 只有一个元素 */
    if (left == right) return arr[left];

    int mid = left + (right - left) / 2;

    /* 三种情况取最大值 */
    int leftMax = maxSubarraySum(arr, left, mid);           /* 完全在左半部分 */
    int rightMax = maxSubarraySum(arr, mid + 1, right);     /* 完全在右半部分 */
    int crossMax = maxCrossingSum(arr, left, mid, right);   /* 跨越中间 */

    return max(max(leftMax, rightMax), crossMax);
}

/* ================================================================
 * 案例 3: 快速幂（Fast Power / Binary Exponentiation）
 *
 * 计算 base^exp:
 *   - 如果 exp 是偶数: base^exp = (base^(exp/2))^2
 *   - 如果 exp 是奇数: base^exp = base * base^(exp-1)
 *
 * 时间复杂度: O(log n)   比朴素 O(n) 快得多
 * ================================================================ */

long long fastPower(long long base, int exp) {
    if (exp == 0) return 1;
    if (exp == 1) return base;

    if (exp % 2 == 0) {
        long long half = fastPower(base, exp / 2);
        return half * half;         /* 分治: 只算一半，然后平方 */
    } else {
        return base * fastPower(base, exp - 1);
    }
}

/* 打印数组 */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    printf("========================================\n");
    printf("  分治算法 (Divide and Conquer) 演示\n");
    printf("========================================\n\n");

    /* --- 案例 1: 归并排序 --- */
    printf("【案例 1: 归并排序】\n");
    int arr1[] = {38, 27, 43, 3, 9, 82, 10};
    int n1 = sizeof(arr1) / sizeof(arr1[0]);
    printf("  排序前: "); printArray(arr1, n1);
    mergeSort(arr1, 0, n1 - 1);
    printf("  排序后: "); printArray(arr1, n1);
    printf("  分治过程:\n");
    printf("    [38,27,43,3,9,82,10]\n");
    printf("       /              \\\n");
    printf("  [38,27,43,3]    [9,82,10]\n");
    printf("    /      \\        /    \\\n");
    printf("  [38,27] [43,3]  [9,82] [10]\n");
    printf("   / \\    / \\     / \\\n");
    printf("  38  27 43  3   9  82\n");
    printf("   \\ /    \\ /     \\ /\n");
    printf("  [27,38] [3,43] [9,82] [10]\n");
    printf("    \\      /        \\    /\n");
    printf("  [3,27,38,43]  [9,10,82]\n");
    printf("       \\              /\n");
    printf("  [3,9,10,27,38,43,82]\n");

    /* --- 案例 2: 最大子数组和 --- */
    printf("\n【案例 2: 最大子数组和】\n");
    int arr2[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int n2 = sizeof(arr2) / sizeof(arr2[0]);
    printf("  数组: "); printArray(arr2, n2);
    int maxSum = maxSubarraySum(arr2, 0, n2 - 1);
    printf("  最大子数组和: %d\n", maxSum);
    printf("  对应子数组: [4, -1, 2, 1] = 6\n");

    /* --- 案例 3: 快速幂 --- */
    printf("\n【案例 3: 快速幂】\n");
    printf("  2^10 = %lld\n", fastPower(2, 10));
    printf("  3^5  = %lld\n", fastPower(3, 5));
    printf("  分治过程 (2^10):\n");
    printf("    2^10 = (2^5)^2\n");
    printf("    2^5  = 2 * (2^4)\n");
    printf("    2^4  = (2^2)^2\n");
    printf("    2^2  = (2^1)^2 = 4\n");
    printf("    => 只需 4 次乘法, 而非 10 次\n");

    return 0;
}
