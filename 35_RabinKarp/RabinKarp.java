/*
 * 35. Rabin-Karp 字符串哈希 - Java 实现
 */
import java.util.*;

public class RabinKarp {

    static final long BASE = 31;
    static final long MOD = 1_000_000_007L;

    public static List<Integer> search(String text, String pattern) {
        List<Integer> result = new ArrayList<>();
        int n = text.length(), m = pattern.length();
        if (m > n) return result;

        long power = 1;
        for (int i = 0; i < m - 1; i++) power = (power * BASE) % MOD;

        long patHash = 0, txtHash = 0;
        for (int i = 0; i < m; i++) {
            patHash = (patHash * BASE + pattern.charAt(i)) % MOD;
            txtHash = (txtHash * BASE + text.charAt(i)) % MOD;
        }

        for (int i = 0; i <= n - m; i++) {
            if (patHash == txtHash && text.substring(i, i + m).equals(pattern))
                result.add(i);
            if (i < n - m)
                txtHash = ((txtHash - text.charAt(i) * power % MOD + MOD) * BASE + text.charAt(i + m)) % MOD;
        }
        return result;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  Rabin-Karp (Java)");
        System.out.println("============================================\n");

        String t1 = "AABAACAADAABAABA", p1 = "AABA";
        System.out.printf("text: \"%s\"  pattern: \"%s\"%n", t1, p1);
        System.out.println("匹配位置: " + search(t1, p1));

        String t2 = "hello world hello", p2 = "hello";
        System.out.printf("%ntext: \"%s\"  pattern: \"%s\"%n", t2, p2);
        System.out.println("匹配位置: " + search(t2, p2));
    }
}
