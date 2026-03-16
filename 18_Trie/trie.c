/*
 * ============================================================
 *  18. 字典树 / 前缀树（Trie）
 * ============================================================
 *
 * 【定义】
 *   Trie 是一种树形数据结构，用于高效存储和检索字符串集合中的键。
 *   每个节点代表一个字符，从根到某个节点的路径形成一个前缀。
 *
 * 【结构示意】
 *   插入 "apple", "app", "bat", "bad" 后:
 *
 *         root
 *        /    \
 *       a      b
 *       |      |
 *       p      a
 *       |     / \
 *       p    t*  d*
 *      / \
 *    (*)  l       (* 表示一个单词的结尾)
 *         |
 *         e*
 *
 * 【核心操作】
 *   - insert(word):   插入一个单词，O(L)  L=单词长度
 *   - search(word):   查找完整单词是否存在，O(L)
 *   - startsWith(prefix): 查找是否有以 prefix 开头的单词，O(L)
 *
 * 【应用场景】
 *   - 自动补全（搜索引擎、输入法）
 *   - 拼写检查
 *   - IP 路由（最长前缀匹配）
 *   - 词频统计
 *
 * 【空间/时间】
 *   时间: 所有操作 O(L)，L 为字符串长度
 *   空间: 最坏 O(ALPHABET_SIZE * L * N)，N 为单词数
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define ALPHABET_SIZE 26

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    bool isEndOfWord;  /* 标记是否是某个单词的结尾 */
    int prefixCount;   /* 经过此节点的单词数（用于统计前缀数量） */
} TrieNode;

/* 创建新节点 */
TrieNode* createNode() {
    TrieNode *node = (TrieNode *)malloc(sizeof(TrieNode));
    node->isEndOfWord = false;
    node->prefixCount = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++)
        node->children[i] = NULL;
    return node;
}

/* 插入单词 */
void insert(TrieNode *root, const char *word) {
    TrieNode *curr = root;
    for (int i = 0; word[i] != '\0'; i++) {
        int idx = word[i] - 'a';
        if (curr->children[idx] == NULL) {
            curr->children[idx] = createNode();
        }
        curr = curr->children[idx];
        curr->prefixCount++;
    }
    curr->isEndOfWord = true;
}

/* 查找完整单词 */
bool search(TrieNode *root, const char *word) {
    TrieNode *curr = root;
    for (int i = 0; word[i] != '\0'; i++) {
        int idx = word[i] - 'a';
        if (curr->children[idx] == NULL)
            return false;
        curr = curr->children[idx];
    }
    return curr->isEndOfWord;
}

/* 查找是否有以 prefix 开头的单词 */
bool startsWith(TrieNode *root, const char *prefix) {
    TrieNode *curr = root;
    for (int i = 0; prefix[i] != '\0'; i++) {
        int idx = prefix[i] - 'a';
        if (curr->children[idx] == NULL)
            return false;
        curr = curr->children[idx];
    }
    return true;
}

/* 统计以 prefix 为前缀的单词数量 */
int countPrefix(TrieNode *root, const char *prefix) {
    TrieNode *curr = root;
    for (int i = 0; prefix[i] != '\0'; i++) {
        int idx = prefix[i] - 'a';
        if (curr->children[idx] == NULL)
            return 0;
        curr = curr->children[idx];
    }
    return curr->prefixCount;
}

/* 打印 Trie 中所有单词（DFS） */
void printAllWords(TrieNode *node, char *buffer, int depth) {
    if (node->isEndOfWord) {
        buffer[depth] = '\0';
        printf("    %s\n", buffer);
    }
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            buffer[depth] = 'a' + i;
            printAllWords(node->children[i], buffer, depth + 1);
        }
    }
}

/* 释放 Trie */
void freeTrie(TrieNode *node) {
    if (node == NULL) return;
    for (int i = 0; i < ALPHABET_SIZE; i++)
        freeTrie(node->children[i]);
    free(node);
}

int main() {
    printf("============================================\n");
    printf("  字典树 / 前缀树 (Trie)\n");
    printf("============================================\n\n");

    TrieNode *root = createNode();

    /* 插入单词 */
    const char *words[] = {"apple", "app", "application", "bat", "bad", "badge", "bank"};
    int n = sizeof(words) / sizeof(words[0]);

    printf("插入单词:\n");
    for (int i = 0; i < n; i++) {
        insert(root, words[i]);
        printf("  + \"%s\"\n", words[i]);
    }

    /* 查找测试 */
    printf("\n查找单词:\n");
    const char *queries[] = {"app", "apple", "ap", "bat", "ban", "bank"};
    for (int i = 0; i < 6; i++) {
        printf("  search(\"%s\"): %s\n", queries[i],
               search(root, queries[i]) ? "找到" : "未找到");
    }

    /* 前缀查找 */
    printf("\n前缀查找:\n");
    const char *prefixes[] = {"app", "ba", "ban", "c"};
    for (int i = 0; i < 4; i++) {
        printf("  startsWith(\"%s\"): %s, 数量: %d\n", prefixes[i],
               startsWith(root, prefixes[i]) ? "是" : "否",
               countPrefix(root, prefixes[i]));
    }

    /* 打印所有单词 */
    printf("\nTrie 中所有单词:\n");
    char buffer[100];
    printAllWords(root, buffer, 0);

    freeTrie(root);
    return 0;
}
