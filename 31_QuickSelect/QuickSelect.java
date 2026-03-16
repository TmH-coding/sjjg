/*
 * 31. 快速选择（Quick Select）- Java 实现
 */
import java.util.*;

public class QuickSelect {

    private static Random rand = new Random();

    private static void swap(int[] arr, int i, int j) {
        int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
    }

    private static int partition(int[] arr, int l, int r) {
        int ri = l + rand.nextInt(r - l + 1);
        swap(arr, ri, r);
        int pivot = arr[r], i = l;
        for (int j = l; j < r; j++)
            if (arr[j] <= pivot) swap(arr, i++, j);
        swap(arr, i, r);
        return i;
    }

    /** 第 k 小元素 (k从1开始), 平均 O(n) */
    public static int quickSelect(int[] arr, int k) {
        int[] copy = arr.clone();
        return select(copy, 0, copy.length - 1, k);
    }

    private static int select(int[] arr, int l, int r, int k) {
        if (l == r) return arr[l];
        int p = partition(arr, l, r);
        if (p == k - 1) return arr[p];
        else if (p > k - 1) return select(arr, l, p - 1, k);
        else return select(arr, p + 1, r, k);
    }

    /** 第 k 大元素 */
    public static int kthLargest(int[] arr, int k) {
        return quickSelect(arr, arr.length - k + 1);
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  快速选择 (Java)");
        System.out.println("============================================\n");

        int[] arr = {7, 10, 4, 3, 20, 15, 8, 1};
        System.out.println("数组: " + Arrays.toString(arr) + "\n");

        for (int k = 1; k <= arr.length; k++)
            System.out.printf("  第 %d 小: %d%n", k, quickSelect(arr, k));

        System.out.println("\n  第 1 大(最大): " + kthLargest(arr, 1));
        System.out.println("  第 3 大: " + kthLargest(arr, 3));
        System.out.println("  中位数: " + quickSelect(arr, (arr.length + 1) / 2));
    }
}
