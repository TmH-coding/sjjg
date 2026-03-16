/*
 * ============================================================
 *  5. KMP 字符串匹配算法（Knuth-Morris-Pratt）
 * ============================================================
 *
 * 【问题描述】
 *   给定文本串 text 和模式串 pattern，在 text 中查找 pattern 出现的所有位置。
 *
 * 【朴素算法的问题】
 *   朴素算法: 对 text 的每个位置尝试匹配 pattern，时间 O(n*m)。
 *   当匹配失败时，text 的指针会回退，造成重复比较。
 *
 * 【KMP 的核心思想】
 *   利用已经匹配过的信息，避免回退 text 的指针。
 *   当匹配失败时，通过"部分匹配表"(next/failure 数组)确定 pattern 应该从哪里继续匹配。
 *
 * 【next 数组（部分匹配表 / 前缀函数）】
 *   next[i] 表示 pattern[0..i] 中，最长的相等的"真前缀"和"真后缀"的长度。
 *
 *   例如: pattern = "ABABAC"
 *   ┌──────┬───┬───┬───┬───┬───┬───┐
 *   │ 字符  │ A │ B │ A │ B │ A │ C │
 *   │ 索引  │ 0 │ 1 │ 2 │ 3 │ 4 │ 5 │
 *   │ next  │ 0 │ 0 │ 1 │ 2 │ 3 │ 0 │
 *   └──────┴───┴───┴───┴───┴───┴───┘
 *
 *   next[4] = 3，因为 "ABABA" 的最长相等前后缀是 "ABA"（长度 3）
 *
 * 【为什么 next 数组有用？】
 *   当在位置 j 匹配失败时，pattern 已经匹配了 pattern[0..j-1]，
 *   其中 pattern[0..next[j-1]-1] 等于 pattern 的某个后缀，
 *   所以可以直接跳到 next[j-1] 位置继续匹配，无需回退 text 指针。
 *
 * 【算法步骤】
 *   1. 预处理: 构建 next 数组，O(m)
 *   2. 匹配:
 *      - 用 i 遍历 text，j 遍历 pattern
 *      - 如果 text[i] == pattern[j]，i++, j++
 *      - 如果 j == m，找到一个匹配，j = next[j-1]
 *      - 如果不匹配且 j > 0，j = next[j-1]（利用 next 数组跳转）
 *      - 如果不匹配且 j == 0，i++
 *
 * 【时间复杂度】O(n + m)   n = text长度, m = pattern长度
 * 【空间复杂度】O(m)       存储 next 数组
 */

#include <stdio.h>
#include <string.h>

#define MAX_LEN 10000

/**
 * 构建 next 数组（前缀函数）
 *
 * @param pattern 模式串
 * @param m       模式串长度
 * @param next    输出的 next 数组
 */
void buildNext(const char *pattern, int m, int next[]) {
    next[0] = 0;      /* 第一个字符没有真前缀/后缀 */
    int len = 0;       /* 当前最长相等前后缀的长度 */
    int i = 1;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            next[i] = len;
            i++;
        } else {
            if (len != 0) {
                /* 关键: 利用已计算的 next 数组回退 */
                len = next[len - 1];
                /* 注意: 这里 i 不变，继续用 pattern[len] 比较 */
            } else {
                next[i] = 0;
                i++;
            }
        }
    }
}

/**
 * KMP 搜索
 *
 * @param text    文本串
 * @param pattern 模式串
 */
void kmpSearch(const char *text, const char *pattern) {
    int n = strlen(text);
    int m = strlen(pattern);

    if (m == 0) return;

    int next[m];
    buildNext(pattern, m, next);

    /* 打印 next 数组 */
    printf("  next 数组: ");
    for (int k = 0; k < m; k++) printf("%d ", next[k]);
    printf("\n");

    int i = 0; /* text 的指针 */
    int j = 0; /* pattern 的指针 */
    int found = 0;

    while (i < n) {
        if (text[i] == pattern[j]) {
            i++;
            j++;
        }

        if (j == m) {
            /* 找到一个完整匹配 */
            printf("  找到匹配! 位置 %d: \"", i - j);
            /* 打印上下文 */
            for (int k = 0; k < n; k++) {
                if (k == i - j) printf("[");
                printf("%c", text[k]);
                if (k == i - 1) printf("]");
            }
            printf("\n");
            found++;
            j = next[j - 1]; /* 继续搜索下一个匹配 */
        } else if (i < n && text[i] != pattern[j]) {
            if (j != 0) {
                j = next[j - 1]; /* 利用 next 数组跳转，i 不变 */
            } else {
                i++;
            }
        }
    }

    if (found == 0) {
        printf("  未找到匹配\n");
    } else {
        printf("  共找到 %d 个匹配\n", found);
    }
}

int main() {
    printf("============================================\n");
    printf("  KMP 字符串匹配算法\n");
    printf("============================================\n\n");

    /* 测试 1 */
    printf("【测试 1】\n");
    printf("  Text:    \"ABABDABACDABABCABAB\"\n");
    printf("  Pattern: \"ABABCABAB\"\n");
    kmpSearch("ABABDABACDABABCABAB", "ABABCABAB");

    /* 测试 2 */
    printf("\n【测试 2】\n");
    printf("  Text:    \"AAAAABAAABA\"\n");
    printf("  Pattern: \"AAAB\"\n");
    kmpSearch("AAAAABAAABA", "AAAB");

    /* 测试 3: 多次匹配 */
    printf("\n【测试 3: 重叠匹配】\n");
    printf("  Text:    \"AAAAAAA\"\n");
    printf("  Pattern: \"AAA\"\n");
    kmpSearch("AAAAAAA", "AAA");

    /* 解释 next 数组的构建过程 */
    printf("\n============================================\n");
    printf("  next 数组构建过程示例\n");
    printf("============================================\n\n");
    printf("  Pattern: A B A B A C\n");
    printf("  索引:    0 1 2 3 4 5\n\n");
    printf("  i=0: next[0]=0 (定义)\n");
    printf("  i=1: B != A(len=0), next[1]=0\n");
    printf("  i=2: A == A(len=0), len=1, next[2]=1\n");
    printf("       因为 \"ABA\" 的前缀 \"A\" = 后缀 \"A\"\n");
    printf("  i=3: B == B(len=1), len=2, next[3]=2\n");
    printf("       因为 \"ABAB\" 的前缀 \"AB\" = 后缀 \"AB\"\n");
    printf("  i=4: A == A(len=2), len=3, next[4]=3\n");
    printf("       因为 \"ABABA\" 的前缀 \"ABA\" = 后缀 \"ABA\"\n");
    printf("  i=5: C != B(len=3), len=next[2]=1\n");
    printf("       C != B(len=1), len=next[0]=0\n");
    printf("       C != A(len=0), next[5]=0\n");

    return 0;
}
