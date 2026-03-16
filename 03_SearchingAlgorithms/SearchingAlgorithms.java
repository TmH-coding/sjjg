/*
 * ============================================================
 *  3. 搜索算法（Searching Algorithms）- Java 实现
 *     线性搜索 / 二分查找 (迭代+递归) / 二分变体
 * ============================================================
 */

import java.util.Arrays;

public class SearchingAlgorithms {

    /* ==================== 线性搜索 ==================== */
    /**
     * 线性搜索: 逐个扫描，O(n)
     */
    public static int linearSearch(int[] arr, int target) {
        for (int i = 0; i < arr.length; i++) {
            if (arr[i] == target) return i;
        }
        return -1;
    }

    /* ==================== 二分查找 (迭代) ==================== */
    /**
     * 二分查找迭代版: 每次排除一半，O(log n)
     * 前提: 数组必须有序
     */
    public static int binarySearch(int[] arr, int target) {
        int left = 0, right = arr.length - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (arr[mid] == target)       return mid;
            else if (arr[mid] < target)   left = mid + 1;
            else                          right = mid - 1;
        }
        return -1;
    }

    /* ==================== 二分查找 (递归) ==================== */
    public static int binarySearchRecursive(int[] arr, int left, int right, int target) {
        if (left > right) return -1;

        int mid = left + (right - left) / 2;
        if (arr[mid] == target)       return mid;
        else if (arr[mid] < target)   return binarySearchRecursive(arr, mid + 1, right, target);
        else                          return binarySearchRecursive(arr, left, mid - 1, target);
    }

    /* ==================== 变体: lower_bound ==================== */
    /**
     * 查找第一个 >= target 的位置
     */
    public static int lowerBound(int[] arr, int target) {
        int left = 0, right = arr.length;
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] < target) left = mid + 1;
            else right = mid;
        }
        return left;
    }

    /* ==================== 变体: upper_bound ==================== */
    /**
     * 查找最后一个 <= target 的位置
     */
    public static int upperBound(int[] arr, int target) {
        int left = 0, right = arr.length;
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] <= target) left = mid + 1;
            else right = mid;
        }
        return left - 1;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("      搜索算法演示 (Java)");
        System.out.println("============================================\n");

        // --- 线性搜索 ---
        System.out.println("【线性搜索】");
        int[] arr1 = {64, 34, 25, 12, 22, 11, 90};
        System.out.println("  数组(无序): " + Arrays.toString(arr1));
        System.out.println("  搜索 22: 索引 " + linearSearch(arr1, 22));
        System.out.println("  搜索 100: 索引 " + linearSearch(arr1, 100));

        // --- 二分查找 ---
        System.out.println("\n【二分查找】");
        int[] arr2 = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
        System.out.println("  数组(有序): " + Arrays.toString(arr2));
        System.out.println("  迭代法搜索 23: 索引 " + binarySearch(arr2, 23));
        System.out.println("  递归法搜索 23: 索引 " +
                binarySearchRecursive(arr2, 0, arr2.length - 1, 23));
        System.out.println("  搜索 100: 索引 " + binarySearch(arr2, 100));

        // --- 二分变体 ---
        System.out.println("\n【二分查找变体】");
        int[] arr3 = {1, 3, 3, 3, 5, 7, 9};
        System.out.println("  数组: " + Arrays.toString(arr3));
        System.out.println("  第一个 >= 3 的位置 (lower_bound): " + lowerBound(arr3, 3));
        System.out.println("  最后一个 <= 3 的位置 (upper_bound): " + upperBound(arr3, 3));
        System.out.println("  第一个 >= 4 的位置 (lower_bound): " + lowerBound(arr3, 4));
    }
}
