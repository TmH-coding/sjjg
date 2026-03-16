/*
 * ============================================================
 *  27. 位运算技巧（Bit Manipulation）- Java 实现
 * ============================================================
 */

import java.util.*;

public class BitManipulation {

    /** 案例1: 只出现一次的数字 (XOR) */
    public static int singleNumber(int[] arr) {
        int result = 0;
        for (int n : arr) result ^= n;
        return result;
    }

    /** 案例2: 统计 1 的个数 (Brian Kernighan) */
    public static int countBits(int n) {
        int count = 0;
        while (n != 0) { n &= (n - 1); count++; }
        return count;
    }

    /** 案例3: 不用加号实现加法 */
    public static int add(int a, int b) {
        while (b != 0) {
            int carry = (a & b) << 1;
            a = a ^ b;
            b = carry;
        }
        return a;
    }

    /** 案例4: 位掩码枚举子集 */
    public static List<List<Integer>> subsets(int[] arr) {
        int n = arr.length;
        List<List<Integer>> result = new ArrayList<>();
        for (int mask = 0; mask < (1 << n); mask++) {
            List<Integer> subset = new ArrayList<>();
            for (int i = 0; i < n; i++) {
                if ((mask & (1 << i)) != 0) subset.add(arr[i]);
            }
            result.add(subset);
        }
        return result;
    }

    static String toBin(int n, int bits) {
        StringBuilder sb = new StringBuilder();
        for (int i = bits - 1; i >= 0; i--) sb.append((n >> i) & 1);
        return sb.toString();
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  位运算技巧 (Java)");
        System.out.println("============================================\n");

        // 基础
        System.out.println("【基础】");
        int a = 12, b = 10;
        System.out.printf("  a=%d (%s), b=%d (%s)%n", a, toBin(a, 8), b, toBin(b, 8));
        System.out.printf("  a&b=%d, a|b=%d, a^b=%d%n%n", a & b, a | b, a ^ b);

        // 案例1
        System.out.println("【只出现一次的数字】");
        int[] arr1 = {4, 1, 2, 1, 2};
        System.out.println("  " + Arrays.toString(arr1) + " -> " + singleNumber(arr1));

        // 案例2
        System.out.println("\n【统计1的个数】");
        for (int n : new int[]{11, 128, 255}) {
            System.out.printf("  %3d (%s) -> %d 个 1%n", n, toBin(n, 8), countBits(n));
        }

        // 案例3
        System.out.println("\n【位运算加法】");
        System.out.println("  17 + 28 = " + add(17, 28));

        // 案例4
        System.out.println("\n【位掩码枚举子集 {1,2,3}】");
        List<List<Integer>> subs = subsets(new int[]{1, 2, 3});
        for (int i = 0; i < subs.size(); i++) {
            System.out.printf("  %s (%s): %s%n", toBin(i, 3),
                    String.format("%d", i), subs.get(i));
        }

        // 常用技巧
        System.out.println("\n【常用技巧】");
        System.out.println("  16 是 2 的幂: " + (16 > 0 && (16 & 15) == 0));
        System.out.println("  18 是 2 的幂: " + (18 > 0 && (18 & 17) == 0));
        System.out.println("  lowbit(12) = " + (12 & -12) + " (最低位的1)");
        System.out.println("  12 & 11 = " + (12 & 11) + " (去掉最低位的1)");
    }
}
