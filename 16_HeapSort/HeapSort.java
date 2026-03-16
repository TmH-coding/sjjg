/*
 * ============================================================
 *  16. 堆排序与优先队列 - Java 实现
 * ============================================================
 */

import java.util.Arrays;

public class HeapSort {

    /* ==================== 堆排序 ==================== */

    public static void heapSort(int[] arr) {
        int n = arr.length;

        // 建最大堆 (从最后一个非叶节点开始)
        for (int i = n / 2 - 1; i >= 0; i--) {
            siftDown(arr, n, i);
        }

        // 逐个取出堆顶
        for (int i = n - 1; i > 0; i--) {
            int temp = arr[0]; arr[0] = arr[i]; arr[i] = temp;
            siftDown(arr, i, 0);
        }
    }

    private static void siftDown(int[] arr, int n, int i) {
        int largest = i;
        int left = 2 * i + 1, right = 2 * i + 2;

        if (left < n && arr[left] > arr[largest]) largest = left;
        if (right < n && arr[right] > arr[largest]) largest = right;

        if (largest != i) {
            int temp = arr[i]; arr[i] = arr[largest]; arr[largest] = temp;
            siftDown(arr, n, largest);
        }
    }

    /* ==================== 优先队列 (最大堆) ==================== */

    static int[] heap = new int[1000];
    static int heapSize = 0;

    static void insert(int val) {
        heap[heapSize] = val;
        int i = heapSize++;
        while (i > 0 && heap[i] > heap[(i - 1) / 2]) {
            int temp = heap[i]; heap[i] = heap[(i - 1) / 2]; heap[(i - 1) / 2] = temp;
            i = (i - 1) / 2;
        }
    }

    static int extractMax() {
        int max = heap[0];
        heap[0] = heap[--heapSize];
        siftDown(heap, heapSize, 0);
        return max;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  堆排序 & 优先队列 (Java)");
        System.out.println("============================================\n");

        // 堆排序
        int[] arr = {12, 11, 13, 5, 6, 7, 3, 1};
        System.out.println("排序前: " + Arrays.toString(arr));
        heapSort(arr);
        System.out.println("排序后: " + Arrays.toString(arr));

        // 优先队列
        System.out.println("\n优先队列:");
        int[] vals = {3, 7, 1, 9, 5, 4};
        for (int v : vals) insert(v);
        System.out.print("依次取出最大值: ");
        while (heapSize > 0) System.out.print(extractMax() + " ");
        System.out.println();
    }
}
