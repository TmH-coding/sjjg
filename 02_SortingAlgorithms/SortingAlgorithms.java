/*
 * ============================================================
 *  2. 排序算法（Sorting Algorithms）- Java 实现
 *     冒泡排序 / 计数排序 / 快速排序 / 归并排序 / 基数排序
 * ============================================================
 */

import java.util.Arrays;

public class SortingAlgorithms {

    /* ==================== (1) 冒泡排序 ==================== */
    /**
     * 冒泡排序: 反复比较相邻元素，大的"冒泡"到末尾
     * 时间: O(n²)  空间: O(1)  稳定
     */
    public static void bubbleSort(int[] arr) {
        int n = arr.length;
        for (int i = 0; i < n - 1; i++) {
            boolean swapped = false;
            for (int j = 0; j < n - 1 - i; j++) {
                if (arr[j] > arr[j + 1]) {
                    int temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                    swapped = true;
                }
            }
            if (!swapped) break; // 优化: 已有序
        }
    }

    /* ==================== (2) 计数排序 ==================== */
    /**
     * 计数排序: 统计每个值出现次数，非比较排序
     * 时间: O(n+k)  空间: O(k)  稳定
     * 适用: 数据范围不大的非负整数
     */
    public static void countingSort(int[] arr) {
        int max = Arrays.stream(arr).max().getAsInt();
        int[] count = new int[max + 1];

        // 统计每个值的出现次数
        for (int val : arr) count[val]++;

        // 前缀和
        for (int i = 1; i <= max; i++) count[i] += count[i - 1];

        // 从后向前放置，保证稳定性
        int[] output = new int[arr.length];
        for (int i = arr.length - 1; i >= 0; i--) {
            output[count[arr[i]] - 1] = arr[i];
            count[arr[i]]--;
        }

        System.arraycopy(output, 0, arr, 0, arr.length);
    }

    /* ==================== (3) 快速排序 ==================== */
    /**
     * 快速排序: 分治法，选 pivot 分区，递归排序
     * 时间: 平均 O(nlogn), 最坏 O(n²)  空间: O(logn)  不稳定
     */
    public static void quickSort(int[] arr, int left, int right) {
        if (left >= right) return;

        int pivotIdx = partition(arr, left, right);
        quickSort(arr, left, pivotIdx - 1);
        quickSort(arr, pivotIdx + 1, right);
    }

    private static int partition(int[] arr, int left, int right) {
        int pivot = arr[right];
        int i = left - 1;

        for (int j = left; j < right; j++) {
            if (arr[j] <= pivot) {
                i++;
                int temp = arr[i]; arr[i] = arr[j]; arr[j] = temp;
            }
        }
        int temp = arr[i + 1]; arr[i + 1] = arr[right]; arr[right] = temp;
        return i + 1;
    }

    /* ==================== (4) 归并排序 ==================== */
    /**
     * 归并排序: 分治法，分成两半，递归排序，合并
     * 时间: O(nlogn) 始终  空间: O(n)  稳定
     */
    public static void mergeSort(int[] arr, int left, int right) {
        if (left >= right) return;

        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }

    private static void merge(int[] arr, int left, int mid, int right) {
        int[] L = Arrays.copyOfRange(arr, left, mid + 1);
        int[] R = Arrays.copyOfRange(arr, mid + 1, right + 1);

        int i = 0, j = 0, k = left;
        while (i < L.length && j < R.length) {
            if (L[i] <= R[j]) arr[k++] = L[i++];
            else               arr[k++] = R[j++];
        }
        while (i < L.length) arr[k++] = L[i++];
        while (j < R.length) arr[k++] = R[j++];
    }

    /* ==================== (5) 基数排序 ==================== */
    /**
     * 基数排序: 从低位到高位，逐位用计数排序
     * 时间: O(d*(n+k))  空间: O(n+k)  稳定
     */
    public static void radixSort(int[] arr) {
        int max = Arrays.stream(arr).max().getAsInt();

        for (int exp = 1; max / exp > 0; exp *= 10) {
            countSortByDigit(arr, exp);
        }
    }

    private static void countSortByDigit(int[] arr, int exp) {
        int n = arr.length;
        int[] output = new int[n];
        int[] count = new int[10];

        for (int val : arr) count[(val / exp) % 10]++;
        for (int i = 1; i < 10; i++) count[i] += count[i - 1];

        for (int i = n - 1; i >= 0; i--) {
            int digit = (arr[i] / exp) % 10;
            output[count[digit] - 1] = arr[i];
            count[digit]--;
        }
        System.arraycopy(output, 0, arr, 0, n);
    }

    /* ==================== 主函数 ==================== */

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("      五种排序算法演示 (Java)");
        System.out.println("============================================");

        int[] original = {64, 34, 25, 12, 22, 11, 90, 45};
        System.out.println("原始数组: " + Arrays.toString(original));
        System.out.println();

        // (1) 冒泡排序
        int[] arr1 = original.clone();
        bubbleSort(arr1);
        System.out.println("(1) 冒泡排序: " + Arrays.toString(arr1));

        // (2) 计数排序
        int[] arr2 = original.clone();
        countingSort(arr2);
        System.out.println("(2) 计数排序: " + Arrays.toString(arr2));

        // (3) 快速排序
        int[] arr3 = original.clone();
        quickSort(arr3, 0, arr3.length - 1);
        System.out.println("(3) 快速排序: " + Arrays.toString(arr3));

        // (4) 归并排序
        int[] arr4 = original.clone();
        mergeSort(arr4, 0, arr4.length - 1);
        System.out.println("(4) 归并排序: " + Arrays.toString(arr4));

        // (5) 基数排序
        int[] arr5 = {170, 45, 75, 90, 802, 24, 2, 66};
        System.out.println("\n基数排序 原始: " + Arrays.toString(arr5));
        radixSort(arr5);
        System.out.println("(5) 基数排序: " + Arrays.toString(arr5));
    }
}
