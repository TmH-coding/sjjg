/*
 * ============================================================
 *  4. 埃拉托斯特尼筛法（Sieve of Eratosthenes）
 * ============================================================
 *
 * 【问题描述】
 *   给定一个正整数 n，找出所有小于等于 n 的素数（质数）。
 *
 * 【核心思想】
 *   从 2 开始，将每个素数的倍数标记为合数（非素数）。
 *   标记完成后，未被标记的就是素数。
 *
 * 【算法步骤】
 *   1. 创建布尔数组 isPrime[0..n]，初始全部设为 true
 *   2. 将 isPrime[0] 和 isPrime[1] 设为 false（0 和 1 不是素数）
 *   3. 从 i = 2 开始:
 *      - 如果 isPrime[i] 为 true（i 是素数）:
 *        将 i*i, i*i+i, i*i+2i, ... 全部标记为 false
 *      - i++，继续直到 i*i > n
 *   4. 数组中仍为 true 的位置就是素数
 *
 * 【为什么从 i*i 开始标记？】
 *   因为 i*2, i*3, ..., i*(i-1) 这些数已经被更小的素数标记过了。
 *   例如 i=5 时，5*2 已经被 2 标记，5*3 已经被 3 标记，
 *   所以只需从 5*5=25 开始标记。
 *
 * 【为什么只需到 sqrt(n)？】
 *   如果 n 是合数，它必有一个 <= sqrt(n) 的因子。
 *   所以只需要处理到 sqrt(n) 即可标记出所有合数。
 *
 * 【时间复杂度】O(n log log n) —— 近似线性
 * 【空间复杂度】O(n)
 *
 * 【筛法过程示例 (n=30)】
 *   初始:  2  3  4  5  6  7  8  9  10 11 12 13 14 15 ... 30
 *   筛 2:  2  3  x  5  x  7  x  9  x  11 x  13 x  15 ... (去掉 2 的倍数)
 *   筛 3:  2  3     5     7     x     11    13    x  ... (去掉 3 的倍数)
 *   筛 5:  2  3     5     7          11    13    ... (去掉 5 的倍数, 从 25 开始)
 *   5² = 25 < 30, 但 6² = 36 > 30，所以到 5 就结束了
 */

#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#define MAX_N 200

/**
 * 埃氏筛法
 * @param n     求 [2, n] 范围内的所有素数
 * @param isPrime 输出数组，isPrime[i] 表示 i 是否为素数
 * @return 素数的个数
 */
int sieveOfEratosthenes(int n, bool isPrime[]) {
    /* 初始化: 假设所有数都是素数 */
    for (int i = 0; i <= n; i++) {
        isPrime[i] = true;
    }
    isPrime[0] = false;
    isPrime[1] = false;

    /* 核心筛法 */
    for (int i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            /* i 是素数，将 i 的所有倍数标记为合数 */
            /* 从 i*i 开始，因为 i*2, i*3, ..., i*(i-1) 已经被更小的素数处理过 */
            for (int j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    }

    /* 统计素数个数 */
    int count = 0;
    for (int i = 2; i <= n; i++) {
        if (isPrime[i]) count++;
    }
    return count;
}

int main() {
    printf("============================================\n");
    printf("  埃拉托斯特尼筛法 (Sieve of Eratosthenes)\n");
    printf("============================================\n\n");

    int n = 100;
    bool isPrime[MAX_N + 1];

    int count = sieveOfEratosthenes(n, isPrime);

    printf("[2, %d] 范围内共有 %d 个素数:\n\n", n, count);

    /* 打印素数表 */
    int printed = 0;
    for (int i = 2; i <= n; i++) {
        if (isPrime[i]) {
            printf("%4d", i);
            printed++;
            if (printed % 10 == 0) printf("\n");
        }
    }
    if (printed % 10 != 0) printf("\n");

    /* 演示筛法过程 (小范围) */
    printf("\n筛法过程演示 (n=30):\n");
    int small_n = 30;
    bool demo[31];
    for (int i = 0; i <= small_n; i++) demo[i] = true;
    demo[0] = demo[1] = false;

    printf("初始: ");
    for (int i = 2; i <= small_n; i++) printf("%3d", i);
    printf("\n");

    for (int i = 2; i * i <= small_n; i++) {
        if (demo[i]) {
            printf("筛%2d: ", i);
            for (int j = i * i; j <= small_n; j += i) {
                demo[j] = false;
            }
            for (int k = 2; k <= small_n; k++) {
                if (demo[k]) printf("%3d", k);
                else         printf("  .");
            }
            printf("\n");
        }
    }

    printf("\n素数: ");
    for (int i = 2; i <= small_n; i++) {
        if (demo[i]) printf("%d ", i);
    }
    printf("\n");

    return 0;
}
