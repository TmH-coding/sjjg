/*
 * ============================================================
 *  37. 最大流算法 — Edmonds-Karp (BFS 增广路)
 * ============================================================
 *
 * 【问题】网络流: 给定有向图，每条边有容量，求从源点 s 到汇点 t 的最大流量。
 *
 * 【Ford-Fulkerson 方法】
 *   反复找从 s 到 t 的增广路，沿路增加流量，直到没有增广路。
 *   关键: 需要"反向边"允许"退流"。
 *
 * 【Edmonds-Karp = Ford-Fulkerson + BFS 找增广路】
 *   用 BFS 找最短增广路，保证时间 O(V * E²)
 *
 * 【反向边的意义】
 *   如果正向边容量用了 f，则反向边容量变为 f。
 *   反向边允许后续增广路"撤销"之前的决定。
 *
 * 时间: O(V * E²)
 */

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAXV 100
#define INF 0x3f3f3f3f

int capacity[MAXV][MAXV]; /* 残余容量 */
int parent[MAXV];
int n; /* 顶点数 */

/* BFS 找从 s 到 t 的增广路，返回瓶颈容量 */
int bfs(int s, int t) {
    memset(parent, -1, sizeof(parent));
    parent[s] = s;

    int queue[MAXV], front = 0, rear = 0;
    queue[rear++] = s;

    while (front < rear) {
        int u = queue[front++];
        for (int v = 0; v < n; v++) {
            if (parent[v] == -1 && capacity[u][v] > 0) {
                parent[v] = u;
                if (v == t) {
                    /* 计算瓶颈 */
                    int bottleneck = INF;
                    int curr = t;
                    while (curr != s) {
                        int prev = parent[curr];
                        if (capacity[prev][curr] < bottleneck)
                            bottleneck = capacity[prev][curr];
                        curr = prev;
                    }
                    return bottleneck;
                }
                queue[rear++] = v;
            }
        }
    }
    return 0; /* 无增广路 */
}

/* Edmonds-Karp 求最大流 */
int maxFlow(int s, int t) {
    int flow = 0;
    int augment;
    int round = 0;

    while ((augment = bfs(s, t)) > 0) {
        round++;
        flow += augment;

        /* 更新残余图 */
        int curr = t;
        printf("  增广路 %d (流量 %d): ", round, augment);
        while (curr != s) {
            int prev = parent[curr];
            printf("%d<-", curr);
            capacity[prev][curr] -= augment;
            capacity[curr][prev] += augment; /* 反向边 */
            curr = prev;
        }
        printf("%d\n", s);
    }

    return flow;
}

int main() {
    printf("============================================\n");
    printf("  最大流 (Edmonds-Karp)\n");
    printf("============================================\n\n");

    /*
     * 网络流图:
     *     s(0) --16--> 1 --12--> t(5)
     *     s(0) --13--> 2
     *     1 --10--> 2
     *     2 --14--> 4
     *     1 ----> 3 (cap 9)
     *     3 --20--> t(5)
     *     2 ----> 3 (cap 4)
     *     4 ----> 3 (cap 7)
     *     4 ----> t(5) (cap 4)
     */
    n = 6;
    memset(capacity, 0, sizeof(capacity));

    capacity[0][1] = 16; capacity[0][2] = 13;
    capacity[1][2] = 10; capacity[1][3] = 9;
    capacity[2][1] = 4;  capacity[2][4] = 14;
    capacity[3][2] = 0;  capacity[3][5] = 20;
    capacity[4][3] = 7;  capacity[4][5] = 4;

    printf("源点: 0, 汇点: 5\n\n");
    int result = maxFlow(0, 5);
    printf("\n最大流: %d\n", result);

    return 0;
}
