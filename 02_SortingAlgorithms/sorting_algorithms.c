/*
 * ============================================================
 *  2. 排序算法（Sorting Algorithms）—— 五种排序算法
 * ============================================================
 *
 * ┌────────────┬──────────┬──────────┬──────────┬────────┬────────┐
 * │ 算法       │ 最好     │ 平均     │ 最坏     │ 空间   │ 稳定性 │
 * ├────────────┼──────────┼──────────┼──────────┼────────┼────────┤
 * │ 冒泡排序   │ O(n)     │ O(n²)    │ O(n²)    │ O(1)   │ 稳定   │
 * │ 快速排序   │ O(nlogn) │ O(nlogn) │ O(n²)    │ O(logn)│ 不稳定 │
 * │ 归并排序   │ O(nlogn) │ O(nlogn) │ O(nlogn) │ O(n)   │ 稳定   │
 * │ 计数排序   │ O(n+k)   │ O(n+k)   │ O(n+k)   │ O(k)   │ 稳定   │
 * │ 基数排序   │ O(d*n)   │ O(d*n)   │ O(d*n)   │ O(n+k) │ 稳定   │
 * └────────────┴──────────┴──────────┴──────────┴────────┴────────┘
 *  n=元素数量  k=数值范围  d=最大位数
 */

#include <stdio.h>
#include <string.h>

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) dest[i] = src[i];
}

/* ================================================================
 * (1) 冒泡排序（Bubble Sort）
 *
 * 【原理】
 *   反复遍历数组，比较相邻元素，如果顺序错误就交换。
 *   每一轮遍历会把当前最大的元素"冒泡"到末尾。
 *
 * 【优化】设置 swapped 标志，如果某一轮没有发生交换，说明已经有序，提前结束。
 *
 * 时间: 最好 O(n), 平均/最坏 O(n²)   空间: O(1)   稳定
 * ================================================================ */
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                /* 交换相邻元素 */
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break; /* 优化: 没有交换说明已有序 */
    }
}

/* ================================================================
 * (2) 计数排序（Counting Sort）
 *
 * 【原理】（非比较排序）
 *   1. 找到数组中的最大值 maxVal
 *   2. 创建计数数组 count[0..maxVal]，统计每个值出现的次数
 *   3. 对 count 做前缀和，得到每个值在输出数组中的位置
 *   4. 从后向前遍历原数组，将元素放到正确位置（保证稳定性）
 *
 * 【适用条件】数据范围不大（k 不远大于 n）
 *
 * 时间: O(n+k)   空间: O(k)   稳定
 * ================================================================ */
void countingSort(int arr[], int n) {
    /* 找最大值 */
    int maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxVal) maxVal = arr[i];
    }

    /* 计数 */
    int count[maxVal + 1];
    memset(count, 0, sizeof(count));
    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    /* 前缀和: count[i] 表示 <= i 的元素个数 */
    for (int i = 1; i <= maxVal; i++) {
        count[i] += count[i - 1];
    }

    /* 从后向前遍历，保证稳定性 */
    int output[n];
    for (int i = n - 1; i >= 0; i--) {
        output[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }

    /* 复制回原数组 */
    for (int i = 0; i < n; i++) arr[i] = output[i];
}

/* ================================================================
 * (3) 快速排序（Quick Sort）
 *
 * 【原理】分治法
 *   1. 选择一个"基准"元素（pivot）
 *   2. 分区（Partition）: 将小于 pivot 的放左边，大于的放右边
 *   3. 递归排序左右两部分
 *
 * 【关键: 分区操作】
 *   使用 Lomuto 分区方案:
 *   - 选最后一个元素作为 pivot
 *   - 维护指针 i，使 arr[left..i] 都 <= pivot
 *   - 遍历数组，遇到 <= pivot 的元素就与 arr[i+1] 交换
 *
 * 时间: 最好/平均 O(nlogn), 最坏 O(n²)   空间: O(logn)   不稳定
 * ================================================================ */
int partition(int arr[], int left, int right) {
    int pivot = arr[right]; /* 选最后一个元素作为基准 */
    int i = left - 1;       /* i 指向最后一个 <= pivot 的元素 */

    for (int j = left; j < right; j++) {
        if (arr[j] <= pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    /* 将 pivot 放到正确位置 */
    int temp = arr[i + 1];
    arr[i + 1] = arr[right];
    arr[right] = temp;

    return i + 1; /* pivot 的最终位置 */
}

void quickSort(int arr[], int left, int right) {
    if (left >= right) return;

    int pivotIdx = partition(arr, left, right);
    quickSort(arr, left, pivotIdx - 1);  /* 排序左半部分 */
    quickSort(arr, pivotIdx + 1, right); /* 排序右半部分 */
}

/* ================================================================
 * (4) 归并排序（Merge Sort）
 *
 * 【原理】分治法
 *   1. 将数组从中间分成两半
 *   2. 递归排序左右两半
 *   3. 合并两个有序数组
 *
 * 时间: O(nlogn) 始终   空间: O(n)   稳定
 * ================================================================ */
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int L[n1], R[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else               arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(int arr[], int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

/* ================================================================
 * (5) 基数排序（Radix Sort）
 *
 * 【原理】（非比较排序）
 *   从最低位（个位）到最高位，依次对每一位使用稳定的计数排序。
 *
 *   例如: 排序 [170, 45, 75, 90, 802, 24, 2, 66]
 *   按个位排序 -> [170, 90, 802, 2, 24, 45, 75, 66]
 *   按十位排序 -> [802, 2, 24, 45, 66, 170, 75, 90]
 *   按百位排序 -> [2, 24, 45, 66, 75, 90, 170, 802]
 *
 * 【为什么从低位开始？】
 *   因为每一位的排序是稳定的，低位排好的顺序在高位相同时会保留。
 *
 * 时间: O(d*(n+k))   d=位数, k=基数(通常10)   空间: O(n+k)   稳定
 * ================================================================ */

/* 获取数组中的最大值 */
int getMax(int arr[], int n) {
    int mx = arr[0];
    for (int i = 1; i < n; i++)
        if (arr[i] > mx) mx = arr[i];
    return mx;
}

/* 按某一位进行计数排序 */
void countSortByDigit(int arr[], int n, int exp) {
    int output[n];
    int count[10] = {0};

    /* 统计当前位上每个数字出现的次数 */
    for (int i = 0; i < n; i++)
        count[(arr[i] / exp) % 10]++;

    /* 前缀和 */
    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];

    /* 从后向前遍历，保证稳定性 */
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }

    for (int i = 0; i < n; i++) arr[i] = output[i];
}

void radixSort(int arr[], int n) {
    int maxVal = getMax(arr, n);

    /* 从个位开始，依次对每一位排序 */
    for (int exp = 1; maxVal / exp > 0; exp *= 10) {
        countSortByDigit(arr, n, exp);
    }
}

int main() {
    int original[] = {64, 34, 25, 12, 22, 11, 90, 45};
    int n = sizeof(original) / sizeof(original[0]);
    int arr[n];

    printf("============================================\n");
    printf("      五种排序算法演示\n");
    printf("============================================\n");
    printf("原始数组: "); printArray(original, n);
    printf("\n");

    /* (1) 冒泡排序 */
    printf("--- (1) 冒泡排序 (Bubble Sort) ---\n");
    copyArray(original, arr, n);
    bubbleSort(arr, n);
    printf("  结果: "); printArray(arr, n);

    /* (2) 计数排序 */
    printf("\n--- (2) 计数排序 (Counting Sort) ---\n");
    copyArray(original, arr, n);
    countingSort(arr, n);
    printf("  结果: "); printArray(arr, n);

    /* (3) 快速排序 */
    printf("\n--- (3) 快速排序 (Quick Sort) ---\n");
    copyArray(original, arr, n);
    quickSort(arr, 0, n - 1);
    printf("  结果: "); printArray(arr, n);

    /* (4) 归并排序 */
    printf("\n--- (4) 归并排序 (Merge Sort) ---\n");
    copyArray(original, arr, n);
    mergeSort(arr, 0, n - 1);
    printf("  结果: "); printArray(arr, n);

    /* (5) 基数排序 */
    printf("\n--- (5) 基数排序 (Radix Sort) ---\n");
    int arr5[] = {170, 45, 75, 90, 802, 24, 2, 66};
    int n5 = sizeof(arr5) / sizeof(arr5[0]);
    printf("  原始: "); printArray(arr5, n5);
    radixSort(arr5, n5);
    printf("  结果: "); printArray(arr5, n5);

    return 0;
}
