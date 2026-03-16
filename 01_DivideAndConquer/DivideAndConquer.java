/*
 * ============================================================
 *  1. 分治算法（Divide and Conquer）- Java 实现
 * ============================================================
 *
 *  案例1: 归并排序        —— 分治排序的典范
 *  案例2: 最大子数组和     —— 分治求解优化问题
 *  案例3: 快速幂          —— 分治减少计算量
 */

import java.util.Arrays;

public class DivideAndConquer {

    /* ==================== 案例 1: 归并排序 ==================== */

    public static void mergeSort(int[] arr, int left, int right) {
        if (left >= right) return;

        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);       // 分治: 排序左半
        mergeSort(arr, mid + 1, right);  // 分治: 排序右半
        merge(arr, left, mid, right);    // 合并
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

    /* ==================== 案例 2: 最大子数组和 ==================== */

    public static int maxSubarraySum(int[] arr, int left, int right) {
        if (left == right) return arr[left];

        int mid = left + (right - left) / 2;
        int leftMax  = maxSubarraySum(arr, left, mid);
        int rightMax = maxSubarraySum(arr, mid + 1, right);
        int crossMax = maxCrossingSum(arr, left, mid, right);

        return Math.max(Math.max(leftMax, rightMax), crossMax);
    }

    private static int maxCrossingSum(int[] arr, int left, int mid, int right) {
        // 从 mid 向左扫描
        int leftSum = Integer.MIN_VALUE, sum = 0;
        for (int i = mid; i >= left; i--) {
            sum += arr[i];
            leftSum = Math.max(leftSum, sum);
        }
        // 从 mid+1 向右扫描
        int rightSum = Integer.MIN_VALUE;
        sum = 0;
        for (int i = mid + 1; i <= right; i++) {
            sum += arr[i];
            rightSum = Math.max(rightSum, sum);
        }
        return leftSum + rightSum;
    }

    /* ==================== 案例 3: 快速幂 ==================== */

    /**
     * 快速幂: 计算 base^exp
     * 偶数: base^exp = (base^(exp/2))^2
     * 奇数: base^exp = base * base^(exp-1)
     * 时间复杂度: O(log n)
     */
    public static long fastPower(long base, int exp) {
        if (exp == 0) return 1;
        if (exp == 1) return base;

        if (exp % 2 == 0) {
            long half = fastPower(base, exp / 2);
            return half * half;
        } else {
            return base * fastPower(base, exp - 1);
        }
    }

    public static void main(String[] args) {
        System.out.println("========================================");
        System.out.println("  分治算法 (Divide and Conquer) 演示");
        System.out.println("========================================\n");

        // --- 案例 1: 归并排序 ---
        System.out.println("【案例 1: 归并排序】");
        int[] arr1 = {38, 27, 43, 3, 9, 82, 10};
        System.out.println("  排序前: " + Arrays.toString(arr1));
        mergeSort(arr1, 0, arr1.length - 1);
        System.out.println("  排序后: " + Arrays.toString(arr1));

        // --- 案例 2: 最大子数组和 ---
        System.out.println("\n【案例 2: 最大子数组和】");
        int[] arr2 = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
        System.out.println("  数组: " + Arrays.toString(arr2));
        int maxSum = maxSubarraySum(arr2, 0, arr2.length - 1);
        System.out.println("  最大子数组和: " + maxSum);
        System.out.println("  对应子数组: [4, -1, 2, 1] = 6");

        // --- 案例 3: 快速幂 ---
        System.out.println("\n【案例 3: 快速幂】");
        System.out.println("  2^10 = " + fastPower(2, 10));
        System.out.println("  3^5  = " + fastPower(3, 5));
        System.out.println("  分治: 2^10 -> (2^5)^2 -> (2*2^4)^2 -> 只需 O(log n) 次乘法");
    }
}
