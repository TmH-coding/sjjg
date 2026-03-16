/*
 * ============================================================
 *  36. Tarjan 强连通分量（Strongly Connected Components）
 * ============================================================
 *
 * 【定义】
 *   在有向图中，如果两个顶点 u、v 可以互相到达，则它们强连通。
 *   强连通分量 (SCC) 是最大的强连通子图。
 *
 * 【Tarjan 算法核心思想】
 *   基于 DFS，为每个节点维护两个值:
 *   - dfn[u]: DFS 发现时间（编号）
 *   - low[u]: u 能到达的最小 dfn 值（通过子树和回边）
 *
 *   当 dfn[u] == low[u] 时，u 是一个 SCC 的根节点，
 *   弹出栈中 u 之上的所有节点，它们构成一个 SCC。
 *
 * 时间: O(V + E)
 *
 * 【应用】缩点、2-SAT、关键路径
 */

#include <stdio.h>
#include <stdbool.h>

#define MAXV 100
#define MAXE 500

/* 邻接表 */
int head[MAXV], to[MAXE], nxt[MAXE], edgeCnt;
void addEdge(int u, int v) {
    to[edgeCnt] = v; nxt[edgeCnt] = head[u]; head[u] = edgeCnt++;
}

int dfn[MAXV], low[MAXV], timer;
int stk[MAXV], top;
bool inStack[MAXV];
int sccId[MAXV], sccCount;

int min(int a, int b) { return a < b ? a : b; }

void tarjanDFS(int u) {
    dfn[u] = low[u] = ++timer;
    stk[top++] = u;
    inStack[u] = true;

    for (int e = head[u]; e != -1; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) {
            tarjanDFS(v);
            low[u] = min(low[u], low[v]);
        } else if (inStack[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }

    /* 如果 u 是 SCC 的根 */
    if (dfn[u] == low[u]) {
        sccCount++;
        printf("  SCC %d: {", sccCount);
        int v;
        do {
            v = stk[--top];
            inStack[v] = false;
            sccId[v] = sccCount;
            printf("%d ", v);
        } while (v != u);
        printf("}\n");
    }
}

void tarjan(int n) {
    for (int i = 0; i < n; i++) {
        dfn[i] = low[i] = 0;
        inStack[i] = false;
    }
    timer = 0; top = 0; sccCount = 0;

    for (int i = 0; i < n; i++)
        if (dfn[i] == 0)
            tarjanDFS(i);
}

int main() {
    printf("============================================\n");
    printf("  Tarjan 强连通分量\n");
    printf("============================================\n\n");

    /*
     * 有向图:
     *  0 -> 1 -> 2 -> 0  (SCC: {0,1,2})
     *       1 -> 3 -> 4 -> 3  (SCC: {3,4})
     *            2 -> 5  (SCC: {5})
     */
    int n = 6;
    edgeCnt = 0;
    for (int i = 0; i < n; i++) head[i] = -1;

    addEdge(0, 1); addEdge(1, 2); addEdge(2, 0);
    addEdge(1, 3); addEdge(3, 4); addEdge(4, 3);
    addEdge(2, 5);

    printf("有向图边: 0->1, 1->2, 2->0, 1->3, 3->4, 4->3, 2->5\n\n");
    printf("强连通分量:\n");
    tarjan(n);
    printf("\n共 %d 个 SCC\n", sccCount);

    printf("\n节点所属 SCC:\n");
    for (int i = 0; i < n; i++)
        printf("  节点 %d -> SCC %d\n", i, sccId[i]);

    return 0;
}
