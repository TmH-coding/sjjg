/*
 * ============================================================
 *  33. Manacher 算法（最长回文子串）
 * ============================================================
 *
 * 【问题】给定字符串 s，找出最长的回文子串。
 *
 * 【朴素方法】对每个中心点向两边扩展，O(n²)
 *
 * 【Manacher 算法核心思想】O(n)
 *   1. 预处理: 在字符间插入 '#'，统一奇偶长度
 *      "abba" -> "#a#b#b#a#"
 *
 *   2. 利用已知回文信息加速:
 *      维护当前最右回文边界 R 和对应中心 C
 *      对于位置 i:
 *        - 如果 i < R，利用 i 关于 C 的镜像位置 mirror = 2*C - i
 *          p[i] = min(p[mirror], R - i)  (利用已知信息)
 *        - 然后尝试继续扩展
 *        - 如果扩展超过 R，更新 R 和 C
 *
 *   p[i] 表示以 i 为中心的回文半径
 *
 * 时间: O(n)   空间: O(n)
 */

#include <stdio.h>
#include <string.h>

#define MAXN 200005

int min(int a, int b) { return a < b ? a : b; }

/**
 * Manacher 算法
 * 返回最长回文子串的起始位置和长度
 */
void manacher(const char *s, int *start, int *maxLen) {
    int n = strlen(s);
    if (n == 0) { *start = 0; *maxLen = 0; return; }

    /* 预处理: 插入 '#' */
    int len = 2 * n + 3;
    char t[MAXN];
    t[0] = '^'; /* 左哨兵 */
    t[1] = '#';
    int idx = 2;
    for (int i = 0; i < n; i++) {
        t[idx++] = s[i];
        t[idx++] = '#';
    }
    t[idx++] = '$'; /* 右哨兵 */
    t[idx] = '\0';
    int tLen = idx;

    int p[MAXN]; /* p[i] = 以 i 为中心的回文半径 */
    memset(p, 0, sizeof(int) * tLen);

    int C = 0, R = 0; /* 当前最右回文的中心和右边界 */

    for (int i = 1; i < tLen - 1; i++) {
        int mirror = 2 * C - i;

        /* 利用镜像信息 */
        if (i < R) {
            p[i] = min(p[mirror], R - i);
        }

        /* 尝试扩展 */
        while (t[i + p[i] + 1] == t[i - p[i] - 1]) {
            p[i]++;
        }

        /* 更新最右边界 */
        if (i + p[i] > R) {
            C = i;
            R = i + p[i];
        }
    }

    /* 找最长回文 */
    int maxP = 0, center = 0;
    for (int i = 1; i < tLen - 1; i++) {
        if (p[i] > maxP) {
            maxP = p[i];
            center = i;
        }
    }

    /* 转换回原始字符串的位置 */
    *start = (center - maxP - 1) / 2;
    *maxLen = maxP;
}

int main() {
    printf("============================================\n");
    printf("  Manacher 算法 (最长回文子串)\n");
    printf("============================================\n\n");

    const char *tests[] = {"babad", "cbbd", "abacaba", "aacabdkacaa", "a"};
    int nTests = 5;

    for (int t = 0; t < nTests; t++) {
        int start, maxLen;
        manacher(tests[t], &start, &maxLen);

        printf("  \"%s\"\n", tests[t]);
        printf("    最长回文子串: \"");
        for (int i = start; i < start + maxLen; i++) printf("%c", tests[t][i]);
        printf("\" (长度 %d, 起始位置 %d)\n\n", maxLen, start);
    }

    /* 过程演示 */
    printf("算法过程 (\"abacaba\"):\n");
    printf("  预处理: \"^#a#b#a#c#a#b#a#$\"\n");
    printf("  p[]: 各位置回文半径\n");
    printf("  当 i 在已知最右回文内时，利用镜像加速\n");
    printf("  总时间 O(n): 每个位置最多被扩展一次\n");

    return 0;
}
