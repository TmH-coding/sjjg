/*
 * ============================================================
 *  13. Dijkstra 算法 & Bellman-Ford 算法
 * ============================================================
 *
 * ===================== Dijkstra 算法 =====================
 *
 * 【问题描述】
 *   给定一个带非负权的有向/无向图和一个源点，求源点到所有其他顶点的最短路径。
 *
 * 【核心思想 —— 贪心】
 *   每次从未确定最短距离的节点中选择距离源点最近的节点，确定其最短距离，
 *   然后用该节点更新其邻居的距离。
 *
 * 【算法步骤】
 *   1. 初始化: dist[src] = 0, 其余为 INF; 所有节点标记为未访问
 *   2. 选择未访问节点中 dist 最小的节点 u
 *   3. 标记 u 为已访问
 *   4. 对 u 的每个邻居 v: 如果 dist[u] + weight(u,v) < dist[v]，更新 dist[v]
 *   5. 重复 2-4 直到所有节点都访问过
 *
 * 【时间复杂度】
 *   - 朴素实现: O(V²)
 *   - 优先队列(最小堆): O((V + E) log V)
 *
 * 【限制】不能处理负权边！
 *
 * =================== Bellman-Ford 算法 ===================
 *
 * 【核心思想】
 *   对所有边进行 V-1 次松弛操作。每次松弛尝试通过一条边缩短路径距离。
 *   V-1 次迭代后，如果还能松弛，则存在负权环。
 *
 * 【算法步骤】
 *   1. 初始化: dist[src] = 0, 其余为 INF
 *   2. 执行 V-1 次:
 *      对图中每条边 (u, v, w): 如果 dist[u] + w < dist[v]，更新 dist[v]
 *   3. 第 V 次检查: 如果还能松弛，说明有负权环
 *
 * 【时间复杂度】O(V * E)
 * 【优势】能处理负权边，能检测负权环
 *
 * =============== Dijkstra vs Bellman-Ford 对比 ===============
 *   ┌──────────┬──────────────────┬──────────────────┐
 *   │          │ Dijkstra         │ Bellman-Ford     │
 *   ├──────────┼──────────────────┼──────────────────┤
 *   │ 策略     │ 贪心              │ 动态规划          │
 *   │ 负权边   │ 不能处理          │ 可以处理          │
 *   │ 负权环   │ 无法检测          │ 可以检测          │
 *   │ 时间     │ O((V+E)logV)     │ O(V*E)           │
 *   │ 适用     │ 非负权图          │ 一般带权图        │
 *   └──────────┴──────────────────┴──────────────────┘
 */

#include <stdio.h>
#include <stdbool.h>

#define V 5
#define INF 99999

/* ======================== Dijkstra 算法 (朴素版) ======================== */

void dijkstra(int graph[V][V], int src) {
    int dist[V];        /* dist[i]: src 到 i 的最短距离 */
    bool visited[V];    /* 是否已确定最短距离 */
    int parent[V];      /* 路径追踪 */

    /* 初始化 */
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }
    dist[src] = 0;

    /* 主循环: 执行 V 次 */
    for (int count = 0; count < V; count++) {
        /* 选择未访问节点中 dist 最小的 */
        int u = -1, minDist = INF;
        for (int i = 0; i < V; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1) break; /* 剩余节点不可达 */
        visited[u] = true;

        /* 松弛 u 的所有邻居 */
        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] != 0 &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    /* 输出结果 */
    printf("=== Dijkstra 算法 (源点: %d) ===\n", src);
    printf("%-8s %-10s %s\n", "顶点", "最短距离", "路径");
    for (int i = 0; i < V; i++) {
        printf("%-8d %-10d ", i, dist[i]);
        /* 回溯打印路径 */
        if (i == src) {
            printf("%d", src);
        } else if (dist[i] == INF) {
            printf("不可达");
        } else {
            int path[V], len = 0;
            int curr = i;
            while (curr != -1) {
                path[len++] = curr;
                curr = parent[curr];
            }
            for (int j = len - 1; j >= 0; j--) {
                printf("%d", path[j]);
                if (j > 0) printf(" -> ");
            }
        }
        printf("\n");
    }
}

/* ======================== Bellman-Ford 算法 ======================== */

typedef struct {
    int src, dest, weight;
} Edge;

void bellmanFord(Edge edges[], int numEdges, int numVertices, int src) {
    int dist[numVertices];
    int parent[numVertices];

    /* 初始化 */
    for (int i = 0; i < numVertices; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    /* V-1 次松弛 */
    for (int i = 0; i < numVertices - 1; i++) {
        bool updated = false;
        for (int j = 0; j < numEdges; j++) {
            int u = edges[j].src;
            int v = edges[j].dest;
            int w = edges[j].weight;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                updated = true;
            }
        }
        /* 如果本轮没有更新，可以提前结束 */
        if (!updated) break;
    }

    /* 第 V 次: 检测负权环 */
    bool hasNegCycle = false;
    for (int j = 0; j < numEdges; j++) {
        int u = edges[j].src;
        int v = edges[j].dest;
        int w = edges[j].weight;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            hasNegCycle = true;
            break;
        }
    }

    /* 输出结果 */
    printf("\n=== Bellman-Ford 算法 (源点: %d) ===\n", src);
    if (hasNegCycle) {
        printf("检测到负权环! 最短路径无意义。\n");
        return;
    }

    printf("%-8s %-10s %s\n", "顶点", "最短距离", "路径");
    for (int i = 0; i < numVertices; i++) {
        printf("%-8d %-10d ", i, dist[i] == INF ? -1 : dist[i]);
        if (i == src) {
            printf("%d", src);
        } else if (dist[i] == INF) {
            printf("不可达");
        } else {
            int path[numVertices], len = 0;
            int curr = i;
            while (curr != -1) {
                path[len++] = curr;
                curr = parent[curr];
            }
            for (int j = len - 1; j >= 0; j--) {
                printf("%d", path[j]);
                if (j > 0) printf(" -> ");
            }
        }
        printf("\n");
    }
}

int main() {
    /* ========= Dijkstra 测试 ========= */
    /*
     * 图 (邻接矩阵, 非负权):
     *
     *        10
     *   0 -------> 1
     *   |        / | \
     *  5|     3/   |  \1
     *   |    /     |5  \
     *   ↓  ↙      ↓    ↓
     *   2 -------> 3 --> 4
     *       2          7
     */
    int graph[V][V] = {
        {0, 10, 5, 0, 0},
        {0, 0,  3, 1, 0},
        {0, 0,  0, 2, 0},
        {0, 0,  0, 0, 7},
        {0, 0,  0, 0, 0}
    };

    dijkstra(graph, 0);

    /* ========= Bellman-Ford 测试 (含负权边) ========= */
    /*
     * 有向图 (边列表, 含负权):
     *   0 --6--> 1 --5--> 2
     *   0 --7--> 2
     *   1 ---(-2)--> 3
     *   2 ---(-3)--> 4
     *   3 --9--> 4
     *   4 --7--> 0
     */
    Edge edges[] = {
        {0, 1, 6},
        {0, 2, 7},
        {1, 2, 5},
        {1, 3, -2},
        {2, 4, -3},
        {3, 4, 9},
        {4, 0, 7}
    };
    int numEdges = sizeof(edges) / sizeof(edges[0]);

    bellmanFord(edges, numEdges, V, 0);

    return 0;
}
