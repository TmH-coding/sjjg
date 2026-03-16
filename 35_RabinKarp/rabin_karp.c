/*
 * ============================================================
 *  35. Rabin-Karp 字符串哈希匹配
 * ============================================================
 *
 * 【思想】用哈希值代替逐字符比较，滚动计算子串哈希值。
 *
 * 【滚动哈希】
 *   hash("abc") = a*p² + b*p + c  (p 为基数, 如 31)
 *   从 hash("abc") 推导 hash("bcd"):
 *   hash("bcd") = (hash("abc") - a*p²) * p + d
 *
 *   只需 O(1) 时间计算下一个子串的哈希值!
 *
 * 【处理冲突】哈希匹配后再逐字符验证，避免哈希碰撞的误判。
 *
 * 时间: 平均 O(n+m), 最坏 O(nm)    vs KMP 最坏 O(n+m)
 * 优势: 实现简单，适合多模式匹配
 */

#include <stdio.h>
#include <string.h>

#define BASE 31
#define MOD  1000000007LL

typedef long long ll;

void rabinKarp(const char *text, const char *pattern) {
    int n = strlen(text);
    int m = strlen(pattern);
    if (m > n) { printf("  未找到\n"); return; }

    /* 计算 BASE^(m-1) mod MOD */
    ll power = 1;
    for (int i = 0; i < m - 1; i++)
        power = (power * BASE) % MOD;

    /* 计算 pattern 的哈希值和 text 第一个窗口的哈希值 */
    ll patHash = 0, txtHash = 0;
    for (int i = 0; i < m; i++) {
        patHash = (patHash * BASE + pattern[i]) % MOD;
        txtHash = (txtHash * BASE + text[i]) % MOD;
    }

    int found = 0;

    for (int i = 0; i <= n - m; i++) {
        if (patHash == txtHash) {
            /* 哈希匹配，逐字符验证 */
            if (strncmp(text + i, pattern, m) == 0) {
                printf("  匹配位置 %d\n", i);
                found++;
            }
        }

        /* 滚动哈希: 去掉最左字符，加入下一个字符 */
        if (i < n - m) {
            txtHash = ((txtHash - text[i] * power % MOD + MOD) * BASE + text[i + m]) % MOD;
        }
    }

    if (!found) printf("  未找到\n");
    else printf("  共 %d 个匹配\n", found);
}

int main() {
    printf("============================================\n");
    printf("  Rabin-Karp 字符串哈希\n");
    printf("============================================\n\n");

    printf("【测试 1】\n");
    printf("  text:    \"AABAACAADAABAABA\"\n  pattern: \"AABA\"\n");
    rabinKarp("AABAACAADAABAABA", "AABA");

    printf("\n【测试 2】\n");
    printf("  text:    \"hello world hello\"\n  pattern: \"hello\"\n");
    rabinKarp("hello world hello", "hello");

    printf("\n滚动哈希原理:\n");
    printf("  hash(\"abc\") = a*31^2 + b*31 + c\n");
    printf("  hash(\"bcd\") = (hash(\"abc\") - a*31^2) * 31 + d\n");
    printf("  每次滑动窗口只需 O(1) 更新哈希值\n");

    return 0;
}
