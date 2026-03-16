/*
 * ============================================================
 *  5. KMP 字符串匹配算法 - Java 实现
 * ============================================================
 */

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class KMP {

    /**
     * 构建 next 数组（前缀函数）
     * next[i] = pattern[0..i] 中最长相等真前缀和真后缀的长度
     */
    public static int[] buildNext(String pattern) {
        int m = pattern.length();
        int[] next = new int[m];
        next[0] = 0;
        int len = 0; // 当前匹配的前缀长度
        int i = 1;

        while (i < m) {
            if (pattern.charAt(i) == pattern.charAt(len)) {
                len++;
                next[i] = len;
                i++;
            } else {
                if (len != 0) {
                    len = next[len - 1]; // 回退
                } else {
                    next[i] = 0;
                    i++;
                }
            }
        }
        return next;
    }

    /**
     * KMP 搜索
     *
     * @param text    文本串
     * @param pattern 模式串
     * @return 所有匹配位置的列表
     */
    public static List<Integer> search(String text, String pattern) {
        List<Integer> result = new ArrayList<>();
        int n = text.length();
        int m = pattern.length();

        if (m == 0) return result;

        int[] next = buildNext(pattern);
        System.out.println("  next 数组: " + Arrays.toString(next));

        int i = 0, j = 0;

        while (i < n) {
            if (text.charAt(i) == pattern.charAt(j)) {
                i++;
                j++;
            }

            if (j == m) {
                result.add(i - j);
                j = next[j - 1];
            } else if (i < n && text.charAt(i) != pattern.charAt(j)) {
                if (j != 0) {
                    j = next[j - 1]; // 利用 next 跳转
                } else {
                    i++;
                }
            }
        }
        return result;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  KMP 字符串匹配算法 (Java)");
        System.out.println("============================================\n");

        // 测试 1
        System.out.println("【测试 1】");
        String text1 = "ABABDABACDABABCABAB";
        String pattern1 = "ABABCABAB";
        System.out.println("  Text:    \"" + text1 + "\"");
        System.out.println("  Pattern: \"" + pattern1 + "\"");
        List<Integer> pos1 = search(text1, pattern1);
        System.out.println("  匹配位置: " + pos1);

        // 测试 2
        System.out.println("\n【测试 2】");
        String text2 = "AAAAABAAABA";
        String pattern2 = "AAAB";
        System.out.println("  Text:    \"" + text2 + "\"");
        System.out.println("  Pattern: \"" + pattern2 + "\"");
        List<Integer> pos2 = search(text2, pattern2);
        System.out.println("  匹配位置: " + pos2);

        // 测试 3: 重叠匹配
        System.out.println("\n【测试 3: 重叠匹配】");
        String text3 = "AAAAAAA";
        String pattern3 = "AAA";
        System.out.println("  Text:    \"" + text3 + "\"");
        System.out.println("  Pattern: \"" + pattern3 + "\"");
        List<Integer> pos3 = search(text3, pattern3);
        System.out.println("  匹配位置: " + pos3);
        System.out.println("  共 " + pos3.size() + " 个匹配");

        // 可视化匹配
        System.out.println("\n  可视化:");
        for (int pos : pos3) {
            System.out.printf("    位置%d: ", pos);
            for (int i = 0; i < text3.length(); i++) {
                if (i >= pos && i < pos + pattern3.length())
                    System.out.print("[" + text3.charAt(i) + "]");
                else
                    System.out.print(" " + text3.charAt(i) + " ");
            }
            System.out.println();
        }
    }
}
