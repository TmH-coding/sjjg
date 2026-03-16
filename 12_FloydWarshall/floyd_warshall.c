/*
 * ============================================================
 *  12. 弗洛伊德算法（Floyd-Warshall Algorithm）
 * ============================================================
 *
 * 【问题描述】
 *   求图中所有顶点对之间的最短路径（All-Pairs Shortest Paths）。
 *   可以处理负权边，但不能有负权环。
 *
 * 【核心思想 —— 动态规划】
 *   定义 dist[i][j] 为从 i 到 j 的最短距离。
 *   考虑是否经过中间节点 k:
 *
 *   dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
 *
 *   枚举所有中间节点 k (0 到 V-1)，更新所有 (i, j) 对。
 *
 * 【算法步骤】
 *   1. 初始化 dist[][] 为邻接矩阵（无边为 INF，自身为 0）
 *   2. 三重循环:
 *      for k = 0 to V-1:
 *        for i = 0 to V-1:
 *          for j = 0 to V-1:
 *            dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
 *
 * 【检测负权环】
 *   如果 dist[i][i] < 0，则存在经过节点 i 的负权环。
 *
 * 【时间复杂度】O(V³)
 * 【空间复杂度】O(V²)
 *
 * 【适用场景】
 *   - 图规模较小（V 较小），需要所有点对最短路径
 *   - 可以处理负权边
 *   - 传递闭包问题
 */

#include <stdio.h>

#define V 4
#define INF 99999

int dist[V][V];  /* 最短距离矩阵 */
int next[V][V];  /* 路径追踪矩阵: next[i][j] 表示从 i 到 j 的最短路径上 i 的下一个节点 */

void floydWarshall(int graph[V][V]) {
    /* 初始化 */
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            dist[i][j] = graph[i][j];
            if (graph[i][j] != INF && i != j)
                next[i][j] = j;
            else
                next[i][j] = -1;
        }
    }

    /* 核心: 三重循环
     * k 是中间节点，i 是起点，j 是终点
     * 注意: k 必须是最外层循环！
     */
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }
            }
        }
    }

    /* 检测负权环 */
    for (int i = 0; i < V; i++) {
        if (dist[i][i] < 0) {
            printf("警告: 检测到负权环!\n");
            return;
        }
    }
}

/* 打印从 u 到 v 的最短路径 */
void printPath(int u, int v) {
    if (next[u][v] == -1) {
        printf("无路径");
        return;
    }
    printf("%d", u);
    while (u != v) {
        u = next[u][v];
        printf(" -> %d", u);
    }
}

void printMatrix(int matrix[V][V], const char *name) {
    printf("%s:\n", name);
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (matrix[i][j] == INF)
                printf("%5s", "INF");
            else
                printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    /*
     * 有向带权图 (邻接矩阵):
     *
     *       0 ---3---> 2
     *       |         ↗ |
     *      8|       -2  |1
     *       ↓     /     ↓
     *       1 ----      3
     *         4-->2
     *       1 ←------- 3
     *            7
     */
    int graph[V][V] = {
        {0,   8,   3,   INF},
        {INF, 0,   INF, 4  },
        {INF, INF, 0,   1  },
        {INF, 7,   -2,  0  }
    };

    printf("原始邻接矩阵:\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (graph[i][j] == INF)
                printf("%5s", "INF");
            else
                printf("%5d", graph[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    floydWarshall(graph);

    printMatrix(dist, "最短距离矩阵");

    /* 打印所有点对的最短路径 */
    printf("所有点对最短路径:\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (i != j) {
                printf("  %d -> %d (距离 %d): ", i, j,
                       dist[i][j] == INF ? -1 : dist[i][j]);
                printPath(i, j);
                printf("\n");
            }
        }
    }

    return 0;
}
