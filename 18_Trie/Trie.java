/*
 * ============================================================
 *  18. 字典树 / 前缀树（Trie）- Java 实现
 * ============================================================
 */

import java.util.*;

public class Trie {

    private static final int ALPHABET_SIZE = 26;

    static class TrieNode {
        TrieNode[] children = new TrieNode[ALPHABET_SIZE];
        boolean isEndOfWord;
        int prefixCount;
    }

    private TrieNode root;

    public Trie() {
        root = new TrieNode();
    }

    public void insert(String word) {
        TrieNode curr = root;
        for (char c : word.toCharArray()) {
            int idx = c - 'a';
            if (curr.children[idx] == null)
                curr.children[idx] = new TrieNode();
            curr = curr.children[idx];
            curr.prefixCount++;
        }
        curr.isEndOfWord = true;
    }

    public boolean search(String word) {
        TrieNode curr = root;
        for (char c : word.toCharArray()) {
            int idx = c - 'a';
            if (curr.children[idx] == null) return false;
            curr = curr.children[idx];
        }
        return curr.isEndOfWord;
    }

    public boolean startsWith(String prefix) {
        TrieNode curr = root;
        for (char c : prefix.toCharArray()) {
            int idx = c - 'a';
            if (curr.children[idx] == null) return false;
            curr = curr.children[idx];
        }
        return true;
    }

    public int countPrefix(String prefix) {
        TrieNode curr = root;
        for (char c : prefix.toCharArray()) {
            int idx = c - 'a';
            if (curr.children[idx] == null) return 0;
            curr = curr.children[idx];
        }
        return curr.prefixCount;
    }

    /** DFS 获取所有单词 */
    public List<String> getAllWords() {
        List<String> words = new ArrayList<>();
        dfs(root, new StringBuilder(), words);
        return words;
    }

    private void dfs(TrieNode node, StringBuilder sb, List<String> words) {
        if (node.isEndOfWord) words.add(sb.toString());
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            if (node.children[i] != null) {
                sb.append((char) ('a' + i));
                dfs(node.children[i], sb, words);
                sb.deleteCharAt(sb.length() - 1);
            }
        }
    }

    /** 自动补全: 返回所有以 prefix 开头的单词 */
    public List<String> autoComplete(String prefix) {
        TrieNode curr = root;
        for (char c : prefix.toCharArray()) {
            int idx = c - 'a';
            if (curr.children[idx] == null) return Collections.emptyList();
            curr = curr.children[idx];
        }
        List<String> words = new ArrayList<>();
        dfs(curr, new StringBuilder(prefix), words);
        return words;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  字典树 / 前缀树 (Java)");
        System.out.println("============================================\n");

        Trie trie = new Trie();
        String[] words = {"apple", "app", "application", "bat", "bad", "badge", "bank"};

        System.out.println("插入单词:");
        for (String w : words) {
            trie.insert(w);
            System.out.println("  + \"" + w + "\"");
        }

        System.out.println("\n查找:");
        String[] queries = {"app", "apple", "ap", "bat", "ban", "bank"};
        for (String q : queries) {
            System.out.printf("  search(\"%s\"): %s%n", q, trie.search(q) ? "找到" : "未找到");
        }

        System.out.println("\n前缀统计:");
        String[] prefixes = {"app", "ba", "ban", "c"};
        for (String p : prefixes) {
            System.out.printf("  prefix(\"%s\"): 存在=%s, 数量=%d%n",
                    p, trie.startsWith(p), trie.countPrefix(p));
        }

        System.out.println("\n自动补全 \"app\": " + trie.autoComplete("app"));
        System.out.println("自动补全 \"ba\":  " + trie.autoComplete("ba"));
        System.out.println("\n所有单词: " + trie.getAllWords());
    }
}
