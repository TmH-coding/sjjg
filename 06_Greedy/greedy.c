/*
 * ============================================================
 *  6. 贪心算法（Greedy Algorithm）
 * ============================================================
 *
 * 【核心思想】
 *   在每一步选择中都做出当前看起来最优的选择（局部最优），
 *   期望最终得到全局最优解。
 *
 * 【贪心算法的适用条件】
 *   1. 贪心选择性质: 通过局部最优选择可以到达全局最优
 *   2. 最优子结构: 问题的最优解包含子问题的最优解
 *
 * 【贪心 vs 动态规划】
 *   ┌──────────┬────────────────────┬────────────────────┐
 *   │          │ 贪心算法            │ 动态规划            │
 *   ├──────────┼────────────────────┼────────────────────┤
 *   │ 决策方式  │ 每步选局部最优      │ 考虑所有可能        │
 *   │ 回溯     │ 不回溯              │ 可能需要            │
 *   │ 复杂度   │ 通常更低            │ 通常更高            │
 *   │ 正确性   │ 需要证明            │ 总能找到最优        │
 *   └──────────┴────────────────────┴────────────────────┘
 *
 * 【经典应用】
 *   - 活动选择问题 (Activity Selection)
 *   - 零钱找零问题 (Coin Change — 贪心版)
 *   - 分数背包问题 (Fractional Knapsack)
 *   - Huffman 编码
 *   - Kruskal / Prim 最小生成树
 *   - Dijkstra 最短路径
 */

#include <stdio.h>
#include <stdlib.h>

/* ================================================================
 * 案例 1: 活动选择问题（Activity Selection Problem）
 *
 * 【问题】有 n 个活动，每个活动有开始时间和结束时间。
 *        选择最多的互不重叠的活动。
 *
 * 【贪心策略】按结束时间排序，每次选结束最早的活动。
 *
 * 【为什么正确？】
 *   选择最早结束的活动，能为后续活动留下最多时间。
 *
 * 时间: O(n log n) 排序
 * ================================================================ */

typedef struct {
    int start, end;
    int id; /* 活动编号 */
} Activity;

int compareByEnd(const void *a, const void *b) {
    return ((Activity *)a)->end - ((Activity *)b)->end;
}

void activitySelection(Activity activities[], int n) {
    /* 按结束时间排序 */
    qsort(activities, n, sizeof(Activity), compareByEnd);

    printf("  按结束时间排序后的活动:\n");
    for (int i = 0; i < n; i++) {
        printf("    活动%d: [%d, %d)\n", activities[i].id,
               activities[i].start, activities[i].end);
    }

    printf("\n  贪心选择过程:\n");

    /* 选择第一个活动 */
    printf("    选择活动%d [%d, %d)\n", activities[0].id,
           activities[0].start, activities[0].end);
    int lastEnd = activities[0].end;
    int count = 1;

    /* 依次考虑每个活动 */
    for (int i = 1; i < n; i++) {
        if (activities[i].start >= lastEnd) {
            /* 当前活动的开始时间 >= 上一个选中活动的结束时间 */
            printf("    选择活动%d [%d, %d)  (开始时间 %d >= 上一个结束时间 %d)\n",
                   activities[i].id, activities[i].start, activities[i].end,
                   activities[i].start, lastEnd);
            lastEnd = activities[i].end;
            count++;
        } else {
            printf("    跳过活动%d [%d, %d)  (与已选活动重叠)\n",
                   activities[i].id, activities[i].start, activities[i].end);
        }
    }
    printf("\n  最多可选 %d 个活动\n", count);
}

/* ================================================================
 * 案例 2: 分数背包问题（Fractional Knapsack）
 *
 * 【问题】有 n 个物品，每个有重量和价值。背包容量有限。
 *        物品可以拆分（取一部分），求最大价值。
 *
 * 【贪心策略】按"性价比"（价值/重量）从高到低排序，优先装性价比高的。
 *
 * 【注意】如果物品不可拆分（0-1背包），贪心不一定最优，需要动态规划。
 *
 * 时间: O(n log n)
 * ================================================================ */

typedef struct {
    int weight, value;
    double ratio; /* 性价比 = value / weight */
    int id;
} Item;

int compareByRatio(const void *a, const void *b) {
    double diff = ((Item *)b)->ratio - ((Item *)a)->ratio;
    return (diff > 0) ? 1 : (diff < 0) ? -1 : 0;
}

void fractionalKnapsack(Item items[], int n, int capacity) {
    /* 计算性价比并排序 */
    for (int i = 0; i < n; i++) {
        items[i].ratio = (double)items[i].value / items[i].weight;
    }
    qsort(items, n, sizeof(Item), compareByRatio);

    printf("  按性价比排序:\n");
    for (int i = 0; i < n; i++) {
        printf("    物品%d: 重量=%d, 价值=%d, 性价比=%.2f\n",
               items[i].id, items[i].weight, items[i].value, items[i].ratio);
    }

    double totalValue = 0;
    int remaining = capacity;

    printf("\n  装包过程 (背包容量 %d):\n", capacity);

    for (int i = 0; i < n && remaining > 0; i++) {
        if (items[i].weight <= remaining) {
            /* 整个物品装入 */
            printf("    装入物品%d 全部 (重量 %d, 价值 %d)\n",
                   items[i].id, items[i].weight, items[i].value);
            totalValue += items[i].value;
            remaining -= items[i].weight;
        } else {
            /* 装入一部分 */
            double fraction = (double)remaining / items[i].weight;
            double partValue = items[i].value * fraction;
            printf("    装入物品%d 的 %.1f%% (重量 %d, 价值 %.1f)\n",
                   items[i].id, fraction * 100, remaining, partValue);
            totalValue += partValue;
            remaining = 0;
        }
    }

    printf("\n  背包最大价值: %.1f\n", totalValue);
}

/* ================================================================
 * 案例 3: 零钱找零（Coin Change — 贪心版）
 *
 * 【问题】用最少的硬币凑出指定金额。
 * 【贪心策略】每次选面值最大的硬币。
 * 【注意】贪心只在特定面值组合下正确（如美元硬币系统）。
 *        对于任意面值，需要动态规划。
 * ================================================================ */

void coinChangeGreedy(int coins[], int n, int amount) {
    /* 假设 coins 已降序排列 */
    printf("  找零 %d，硬币面值: ", amount);
    for (int i = 0; i < n; i++) printf("%d ", coins[i]);
    printf("\n");

    int remaining = amount;
    int totalCoins = 0;

    for (int i = 0; i < n && remaining > 0; i++) {
        int count = remaining / coins[i];
        if (count > 0) {
            printf("    使用 %d 枚面值 %d 的硬币\n", count, coins[i]);
            remaining -= count * coins[i];
            totalCoins += count;
        }
    }

    if (remaining == 0) {
        printf("  共使用 %d 枚硬币\n", totalCoins);
    } else {
        printf("  无法用给定硬币凑出!\n");
    }
}

int main() {
    printf("============================================\n");
    printf("      贪心算法 (Greedy Algorithm) 演示\n");
    printf("============================================\n\n");

    /* --- 案例 1: 活动选择 --- */
    printf("【案例 1: 活动选择问题】\n");
    Activity activities[] = {
        {1, 4, 1}, {3, 5, 2}, {0, 6, 3}, {5, 7, 4},
        {3, 9, 5}, {5, 9, 6}, {6, 10, 7}, {8, 11, 8},
        {8, 12, 9}, {2, 14, 10}, {12, 16, 11}
    };
    int nAct = sizeof(activities) / sizeof(activities[0]);
    activitySelection(activities, nAct);

    /* --- 案例 2: 分数背包 --- */
    printf("\n【案例 2: 分数背包问题】\n");
    Item items[] = {
        {10, 60, 0, 1}, {20, 100, 0, 2}, {30, 120, 0, 3}
    };
    int nItems = sizeof(items) / sizeof(items[0]);
    fractionalKnapsack(items, nItems, 50);

    /* --- 案例 3: 零钱找零 --- */
    printf("\n【案例 3: 零钱找零 (贪心)】\n");
    int coins[] = {100, 50, 25, 10, 5, 1};
    coinChangeGreedy(coins, 6, 289);

    return 0;
}
