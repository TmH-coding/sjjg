/*
 * ============================================================
 *  22. 双指针与滑动窗口 - Java 实现
 * ============================================================
 */

import java.util.*;

public class TwoPointers {

    /** 案例1: 有序数组两数之和 (对撞指针) O(n) */
    public static int[] twoSum(int[] arr, int target) {
        int left = 0, right = arr.length - 1;
        while (left < right) {
            int sum = arr[left] + arr[right];
            if (sum == target) return new int[]{left, right};
            else if (sum < target) left++;
            else right--;
        }
        return new int[]{-1, -1};
    }

    /** 案例2: 最长无重复字符子串 (滑动窗口) O(n) */
    public static int longestSubstringNoRepeat(String s) {
        Map<Character, Integer> lastIndex = new HashMap<>();
        int maxLen = 0, left = 0, bestLeft = 0;

        for (int right = 0; right < s.length(); right++) {
            char c = s.charAt(right);
            if (lastIndex.containsKey(c) && lastIndex.get(c) >= left) {
                left = lastIndex.get(c) + 1;
            }
            lastIndex.put(c, right);
            if (right - left + 1 > maxLen) {
                maxLen = right - left + 1;
                bestLeft = left;
            }
        }

        System.out.printf("  \"%s\" -> 最长无重复子串: \"%s\" (长度 %d)%n",
                s, s.substring(bestLeft, bestLeft + maxLen), maxLen);
        return maxLen;
    }

    /** 案例3: 和 >= target 的最短子数组 (滑动窗口) O(n) */
    public static int minSubarrayLen(int[] arr, int target) {
        int left = 0, sum = 0, minLen = Integer.MAX_VALUE, bestLeft = -1;

        for (int right = 0; right < arr.length; right++) {
            sum += arr[right];
            while (sum >= target) {
                if (right - left + 1 < minLen) {
                    minLen = right - left + 1;
                    bestLeft = left;
                }
                sum -= arr[left++];
            }
        }

        if (bestLeft >= 0) {
            System.out.printf("  最短子数组: %s (长度 %d)%n",
                    Arrays.toString(Arrays.copyOfRange(arr, bestLeft, bestLeft + minLen)), minLen);
        }
        return minLen == Integer.MAX_VALUE ? 0 : minLen;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  双指针 & 滑动窗口 (Java)");
        System.out.println("============================================\n");

        // 案例1
        System.out.println("【两数之和 (对撞指针)】");
        int[] arr1 = {2, 7, 11, 15, 19, 25};
        System.out.println("  数组: " + Arrays.toString(arr1));
        int[] res = twoSum(arr1, 26);
        System.out.printf("  目标 26 -> 索引 [%d, %d], 值 %d + %d%n%n",
                res[0], res[1], arr1[res[0]], arr1[res[1]]);

        // 案例2
        System.out.println("【最长无重复子串 (滑动窗口)】");
        longestSubstringNoRepeat("abcabcbb");
        longestSubstringNoRepeat("pwwkew");

        // 案例3
        System.out.println("\n【最短子数组和 >= 7 (滑动窗口)】");
        int[] arr3 = {2, 3, 1, 2, 4, 3};
        System.out.println("  数组: " + Arrays.toString(arr3));
        minSubarrayLen(arr3, 7);
    }
}
