/*
 * 33. Manacher 算法 - Java 实现
 */
public class Manacher {

    /**
     * Manacher 算法: O(n) 求最长回文子串
     * @return [起始索引, 长度]
     */
    public static int[] longestPalindrome(String s) {
        if (s == null || s.isEmpty()) return new int[]{0, 0};

        // 预处理: "abc" -> "^#a#b#c#$"
        StringBuilder sb = new StringBuilder("^#");
        for (char c : s.toCharArray()) { sb.append(c); sb.append('#'); }
        sb.append('$');
        char[] t = sb.toString().toCharArray();

        int[] p = new int[t.length]; // p[i] = 回文半径
        int C = 0, R = 0;

        for (int i = 1; i < t.length - 1; i++) {
            int mirror = 2 * C - i;
            if (i < R) p[i] = Math.min(p[mirror], R - i);

            // 扩展
            while (t[i + p[i] + 1] == t[i - p[i] - 1]) p[i]++;

            // 更新最右边界
            if (i + p[i] > R) { C = i; R = i + p[i]; }
        }

        // 找最长
        int maxLen = 0, center = 0;
        for (int i = 1; i < t.length - 1; i++) {
            if (p[i] > maxLen) { maxLen = p[i]; center = i; }
        }

        int start = (center - maxLen - 1) / 2;
        return new int[]{start, maxLen};
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  Manacher 算法 (Java)");
        System.out.println("============================================\n");

        String[] tests = {"babad", "cbbd", "abacaba", "aacabdkacaa", "a"};

        for (String s : tests) {
            int[] res = longestPalindrome(s);
            int start = res[0], len = res[1];
            System.out.printf("  \"%s\" -> 最长回文: \"%s\" (长度%d, 位置%d)%n",
                    s, s.substring(start, start + len), len, start);
        }

        System.out.println("\n  核心思想:");
        System.out.println("  - 插入'#'统一奇偶: \"abba\" -> \"#a#b#b#a#\"");
        System.out.println("  - 利用已知回文的镜像对称, 避免重复扩展");
        System.out.println("  - 时间 O(n): 每个字符最多被访问常数次");
    }
}
