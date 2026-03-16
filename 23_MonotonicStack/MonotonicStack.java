/*
 * ============================================================
 *  23. 单调栈（Monotonic Stack）- Java 实现
 * ============================================================
 */

import java.util.*;

public class MonotonicStack {

    /** 案例1: 下一个更大元素 O(n) */
    public static int[] nextGreaterElement(int[] arr) {
        int n = arr.length;
        int[] result = new int[n];
        Deque<Integer> stack = new ArrayDeque<>(); // 存值，单调递减

        for (int i = n - 1; i >= 0; i--) {
            while (!stack.isEmpty() && stack.peek() <= arr[i])
                stack.pop();
            result[i] = stack.isEmpty() ? -1 : stack.peek();
            stack.push(arr[i]);
        }
        return result;
    }

    /** 案例2: 柱状图最大矩形面积 O(n) */
    public static int largestRectangle(int[] heights) {
        int n = heights.length;
        Deque<Integer> stack = new ArrayDeque<>(); // 存下标，高度递增
        int maxArea = 0;

        for (int i = 0; i <= n; i++) {
            int curH = (i == n) ? 0 : heights[i];
            while (!stack.isEmpty() && heights[stack.peek()] > curH) {
                int h = heights[stack.pop()];
                int w = stack.isEmpty() ? i : (i - stack.peek() - 1);
                maxArea = Math.max(maxArea, h * w);
            }
            stack.push(i);
        }
        return maxArea;
    }

    /** 案例3: 每日温度 O(n) */
    public static int[] dailyTemperatures(int[] temps) {
        int n = temps.length;
        int[] result = new int[n];
        Deque<Integer> stack = new ArrayDeque<>(); // 存下标，温度递减

        for (int i = 0; i < n; i++) {
            while (!stack.isEmpty() && temps[i] > temps[stack.peek()]) {
                int idx = stack.pop();
                result[idx] = i - idx;
            }
            stack.push(i);
        }
        return result;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  单调栈 (Java)");
        System.out.println("============================================\n");

        // 案例1
        System.out.println("【下一个更大元素】");
        int[] arr1 = {4, 5, 2, 10, 8};
        System.out.println("  输入: " + Arrays.toString(arr1));
        System.out.println("  输出: " + Arrays.toString(nextGreaterElement(arr1)));

        // 案例2
        System.out.println("\n【柱状图最大矩形】");
        int[] h = {2, 1, 5, 6, 2, 3};
        System.out.println("  柱高: " + Arrays.toString(h));
        System.out.println("  最大矩形面积: " + largestRectangle(h));

        // 案例3
        System.out.println("\n【每日温度】");
        int[] temps = {73, 74, 75, 71, 69, 72, 76, 73};
        System.out.println("  温度: " + Arrays.toString(temps));
        System.out.println("  等待: " + Arrays.toString(dailyTemperatures(temps)));
    }
}
