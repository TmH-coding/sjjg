/*
 * ============================================================
 *  25. Huffman 编码 - Java 实现
 * ============================================================
 */

import java.util.*;

public class Huffman {

    static class HuffNode implements Comparable<HuffNode> {
        char ch;
        int freq;
        HuffNode left, right;

        HuffNode(char ch, int freq) {
            this.ch = ch;
            this.freq = freq;
        }

        boolean isLeaf() { return left == null && right == null; }

        @Override
        public int compareTo(HuffNode o) { return this.freq - o.freq; }
    }

    /** 构建 Huffman 树 */
    public static HuffNode buildTree(char[] chars, int[] freq) {
        PriorityQueue<HuffNode> pq = new PriorityQueue<>();
        for (int i = 0; i < chars.length; i++) {
            pq.offer(new HuffNode(chars[i], freq[i]));
        }

        System.out.println("构建过程:");
        while (pq.size() > 1) {
            HuffNode left = pq.poll();
            HuffNode right = pq.poll();

            System.out.printf("  合并: %s(%d) + %s(%d) = (%d)%n",
                    left.isLeaf() ? "'" + left.ch + "'" : "*", left.freq,
                    right.isLeaf() ? "'" + right.ch + "'" : "*", right.freq,
                    left.freq + right.freq);

            HuffNode parent = new HuffNode('\0', left.freq + right.freq);
            parent.left = left;
            parent.right = right;
            pq.offer(parent);
        }

        return pq.poll();
    }

    /** 生成编码表 */
    public static Map<Character, String> generateCodes(HuffNode root) {
        Map<Character, String> codes = new HashMap<>();
        buildCodes(root, "", codes);
        return codes;
    }

    private static void buildCodes(HuffNode node, String code, Map<Character, String> codes) {
        if (node == null) return;
        if (node.isLeaf()) {
            codes.put(node.ch, code.isEmpty() ? "0" : code);
            return;
        }
        buildCodes(node.left, code + "0", codes);
        buildCodes(node.right, code + "1", codes);
    }

    /** 编码字符串 */
    public static String encode(String text, Map<Character, String> codes) {
        StringBuilder sb = new StringBuilder();
        for (char c : text.toCharArray()) {
            sb.append(codes.get(c));
        }
        return sb.toString();
    }

    /** 解码 */
    public static String decode(String encoded, HuffNode root) {
        StringBuilder sb = new StringBuilder();
        HuffNode curr = root;
        for (char bit : encoded.toCharArray()) {
            curr = (bit == '0') ? curr.left : curr.right;
            if (curr.isLeaf()) {
                sb.append(curr.ch);
                curr = root;
            }
        }
        return sb.toString();
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  Huffman 编码 (Java)");
        System.out.println("============================================\n");

        char[] chars = {'a', 'b', 'c', 'd', 'e', 'f'};
        int[] freq   = {5, 9, 12, 13, 16, 45};

        System.out.println("字符频率:");
        for (int i = 0; i < chars.length; i++)
            System.out.printf("  '%c': %d%n", chars[i], freq[i]);
        System.out.println();

        HuffNode root = buildTree(chars, freq);
        Map<Character, String> codes = generateCodes(root);

        System.out.println("\nHuffman 编码:");
        codes.entrySet().stream()
             .sorted(Map.Entry.comparingByKey())
             .forEach(e -> System.out.printf("  '%c': %s%n", e.getKey(), e.getValue()));

        // 编码/解码演示
        System.out.println("\n编码/解码演示:");
        String text = "abcdef";
        String encoded = encode(text, codes);
        String decoded = decode(encoded, root);
        System.out.printf("  原文:  \"%s\"%n", text);
        System.out.printf("  编码:  %s (%d bits)%n", encoded, encoded.length());
        System.out.printf("  解码:  \"%s\"%n", decoded);
        System.out.printf("  等长:  %d bits (3位/字符)%n", text.length() * 3);
        System.out.printf("  压缩率: %.1f%%%n", (1.0 - (double) encoded.length() / (text.length() * 3)) * 100);
    }
}
