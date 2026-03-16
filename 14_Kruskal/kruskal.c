/*
 * ============================================================
 *  14. 克鲁斯卡尔算法（Kruskal's Algorithm）
 * ============================================================
 *
 * 【问题描述】
 *   最小生成树（Minimum Spanning Tree, MST）:
 *   给定一个无向连通带权图，找到一棵包含所有顶点的树，使得边权之和最小。
 *
 * 【核心思想 —— 贪心 + 并查集】
 *   1. 将所有边按权重从小到大排序
 *   2. 依次考虑每条边:
 *      - 如果这条边连接的两个顶点不在同一个连通分量中（不会形成环），
 *        则将这条边加入 MST
 *      - 否则跳过（会形成环）
 *   3. 重复直到 MST 有 V-1 条边
 *
 * 【并查集（Union-Find / Disjoint Set Union）】
 *   用来高效判断两个节点是否在同一个连通分量中:
 *   - Find(x): 查找 x 所在集合的代表元素（路径压缩优化）
 *   - Union(x, y): 合并 x 和 y 所在的集合（按秩合并优化）
 *
 * 【为什么 Kruskal 正确？】
 *   贪心的正确性: 每次选最小权边且不形成环，
 *   根据"切割性质"（Cut Property），这条边一定属于某棵 MST。
 *
 * 【时间复杂度】O(E log E) = O(E log V)  主要是排序
 * 【空间复杂度】O(V + E)
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100
#define MAX_EDGES    500

/* ==================== 边的定义 ==================== */
typedef struct {
    int src, dest, weight;
} Edge;

/* ==================== 并查集 ==================== */
int parent[MAX_VERTICES];
int rank_arr[MAX_VERTICES]; /* 避免与 C 标准库冲突 */

/* 初始化: 每个节点是自己的父亲 */
void makeSet(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rank_arr[i] = 0;
    }
}

/* 查找 (路径压缩) */
int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]); /* 路径压缩: 直接连到根 */
    }
    return parent[x];
}

/* 合并 (按秩合并) */
int unionSets(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);

    if (rootX == rootY) return 0; /* 已在同一集合，合并失败（会形成环） */

    /* 按秩合并: 矮树挂到高树下 */
    if (rank_arr[rootX] < rank_arr[rootY]) {
        parent[rootX] = rootY;
    } else if (rank_arr[rootX] > rank_arr[rootY]) {
        parent[rootY] = rootX;
    } else {
        parent[rootY] = rootX;
        rank_arr[rootX]++;
    }
    return 1; /* 合并成功 */
}

/* ==================== Kruskal 算法 ==================== */

/* 边的比较函数 (按权重升序) */
int compareEdges(const void *a, const void *b) {
    return ((Edge *)a)->weight - ((Edge *)b)->weight;
}

/**
 * Kruskal 算法求最小生成树
 *
 * @param edges    边数组
 * @param numEdges 边数
 * @param numVert  顶点数
 * @param mst      输出: 最小生成树的边
 * @return MST 边数 (成功时为 numVert - 1)
 */
int kruskal(Edge edges[], int numEdges, int numVert, Edge mst[]) {
    /* 第一步: 按权重排序所有边 */
    qsort(edges, numEdges, sizeof(Edge), compareEdges);

    /* 第二步: 初始化并查集 */
    makeSet(numVert);

    int mstCount = 0;
    int totalWeight = 0;

    printf("按权重排序后的边:\n");
    for (int i = 0; i < numEdges; i++) {
        printf("  (%d -- %d) 权重: %d\n", edges[i].src, edges[i].dest, edges[i].weight);
    }
    printf("\n选边过程:\n");

    /* 第三步: 依次考虑每条边 */
    for (int i = 0; i < numEdges && mstCount < numVert - 1; i++) {
        int u = edges[i].src;
        int v = edges[i].dest;
        int w = edges[i].weight;

        /* 检查是否会形成环 */
        if (find(u) != find(v)) {
            /* 不会形成环，加入 MST */
            mst[mstCount++] = edges[i];
            unionSets(u, v);
            totalWeight += w;
            printf("  选择边 (%d -- %d) 权重 %d  ✓ (不形成环)\n", u, v, w);
        } else {
            printf("  跳过边 (%d -- %d) 权重 %d  × (会形成环)\n", u, v, w);
        }
    }

    printf("\nMST 总权重: %d\n", totalWeight);
    return mstCount;
}

int main() {
    /*
     * 无向带权图:
     *
     *      1
     *  0 ------1
     *  |\\      |\\
     *  | \\ 5   | \\ 4
     * 3|  \\    |6 \\
     *  |   \\   |   \\
     *  3----2  4----5
     *     2       7
     *
     * 更具体:
     *  0-1: 1, 0-2: 5, 0-3: 3
     *  1-4: 6, 1-5: 4
     *  2-3: 2, 4-5: 7
     *  2-4: 8, 3-5: 9
     */
    Edge edges[] = {
        {0, 1, 1},
        {0, 2, 5},
        {0, 3, 3},
        {1, 4, 6},
        {1, 5, 4},
        {2, 3, 2},
        {4, 5, 7},
        {2, 4, 8},
        {3, 5, 9}
    };
    int numEdges = sizeof(edges) / sizeof(edges[0]);
    int numVert = 6;

    printf("=== Kruskal 最小生成树算法 ===\n\n");

    Edge mst[MAX_VERTICES];
    int mstSize = kruskal(edges, numEdges, numVert, mst);

    printf("\n最小生成树的边:\n");
    for (int i = 0; i < mstSize; i++) {
        printf("  %d -- %d  (权重 %d)\n", mst[i].src, mst[i].dest, mst[i].weight);
    }

    return 0;
}
