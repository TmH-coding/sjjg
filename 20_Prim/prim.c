/*
 * ============================================================
 *  20. Prim 最小生成树算法
 * ============================================================
 *
 * 【问题】与 Kruskal 相同: 找无向连通带权图的最小生成树 (MST)
 *
 * 【Prim vs Kruskal】
 *   ┌──────────┬─────────────────────┬─────────────────────┐
 *   │          │ Prim                │ Kruskal             │
 *   ├──────────┼─────────────────────┼─────────────────────┤
 *   │ 策略     │ 逐步扩展一棵树      │ 按边权贪心选边       │
 *   │ 数据结构  │ 优先队列(最小堆)    │ 并查集              │
 *   │ 适用     │ 稠密图              │ 稀疏图              │
 *   │ 时间     │ O(V²) 或 O(ElogV)  │ O(ElogE)            │
 *   │ 类似     │ Dijkstra            │ 按边处理            │
 *   └──────────┴─────────────────────┴─────────────────────┘
 *
 * 【Prim 核心思想】
 *   1. 从任意一个顶点开始，将其加入 MST 集合
 *   2. 在所有连接 MST 集合和非 MST 集合的边中，选最小权边
 *   3. 将该边和对应顶点加入 MST
 *   4. 重复 2-3 直到所有顶点都加入 MST
 *
 * 时间: 朴素 O(V²), 优先队列优化 O(E log V)
 */

#include <stdio.h>
#include <stdbool.h>

#define V 6
#define INF 99999

/**
 * Prim 算法 (朴素版, 邻接矩阵)
 */
void prim(int graph[V][V]) {
    int key[V];       /* key[v] = 当前连接 v 到 MST 的最小边权 */
    int parent[V];    /* parent[v] = v 在 MST 中的父节点 */
    bool inMST[V];    /* 是否已加入 MST */

    /* 初始化 */
    for (int i = 0; i < V; i++) {
        key[i] = INF;
        parent[i] = -1;
        inMST[i] = false;
    }
    key[0] = 0; /* 从顶点 0 开始 */

    printf("  Prim 算法过程:\n");

    int totalWeight = 0;

    for (int count = 0; count < V; count++) {
        /* 找 key 值最小的未加入 MST 的顶点 */
        int u = -1, minKey = INF;
        for (int i = 0; i < V; i++) {
            if (!inMST[i] && key[i] < minKey) {
                minKey = key[i];
                u = i;
            }
        }

        inMST[u] = true;
        totalWeight += key[u];

        if (parent[u] != -1) {
            printf("    加入顶点 %d, 边 (%d -- %d) 权重 %d\n",
                   u, parent[u], u, key[u]);
        } else {
            printf("    起始顶点 %d\n", u);
        }

        /* 更新与 u 相邻的顶点的 key 值 */
        for (int v = 0; v < V; v++) {
            if (graph[u][v] != 0 && !inMST[v] && graph[u][v] < key[v]) {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\n  MST 的边:\n");
    for (int i = 1; i < V; i++) {
        printf("    %d -- %d  (权重 %d)\n", parent[i], i, key[i]);
    }
    printf("  MST 总权重: %d\n", totalWeight);
}

int main() {
    printf("============================================\n");
    printf("  Prim 最小生成树算法\n");
    printf("============================================\n\n");

    /* 邻接矩阵表示的无向带权图 */
    int graph[V][V] = {
        {0, 1, 5, 3, 0, 0},
        {1, 0, 0, 0, 6, 4},
        {5, 0, 0, 2, 0, 8},
        {3, 0, 2, 0, 0, 9},
        {0, 6, 0, 0, 0, 7},
        {0, 4, 8, 9, 7, 0}
    };

    printf("邻接矩阵 (0 表示无边):\n    ");
    for (int i = 0; i < V; i++) printf("%3d", i);
    printf("\n");
    for (int i = 0; i < V; i++) {
        printf("  %d:", i);
        for (int j = 0; j < V; j++) printf("%3d", graph[i][j]);
        printf("\n");
    }
    printf("\n");

    prim(graph);

    return 0;
}
