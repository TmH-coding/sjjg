/*
 * ============================================================
 *  15. 拓扑排序（Topological Sorting）
 * ============================================================
 *
 * 【问题描述】
 *   对一个有向无环图（DAG, Directed Acyclic Graph）的所有顶点排成一个线性序列，
 *   使得对于图中的每一条有向边 (u, v)，u 在序列中都排在 v 的前面。
 *
 *   典型应用:
 *   - 任务调度（先修课程、编译依赖）
 *   - 工作流排序
 *   - 包管理器的依赖解析
 *
 * 【方法一: Kahn 算法 (BFS)】
 *   基于入度的 BFS 方法:
 *   1. 计算每个节点的入度
 *   2. 将所有入度为 0 的节点入队
 *   3. 取出队首节点，加入结果序列
 *   4. 将该节点所有邻居的入度减 1，若入度变为 0 则入队
 *   5. 重复 3-4 直到队列为空
 *   6. 如果结果序列长度 < 顶点数，说明有环
 *
 * 【方法二: DFS 方法】
 *   基于后序遍历的 DFS 方法:
 *   1. 对每个未访问的节点执行 DFS
 *   2. 在 DFS 中，先递归访问所有邻居
 *   3. 当前节点所有邻居都访问完后，将当前节点压入栈
 *   4. 最后弹出栈中所有元素即为拓扑排序结果
 *
 * 【时间复杂度】O(V + E)
 * 【空间复杂度】O(V)
 *
 * 【注意】只有 DAG 才有拓扑排序。如果图有环，则不存在拓扑排序。
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_V 100

/* ==================== 邻接表 ==================== */
typedef struct AdjNode {
    int vertex;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    AdjNode *head[MAX_V];
    int numVertices;
} Graph;

Graph* createGraph(int v) {
    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->numVertices = v;
    for (int i = 0; i < v; i++) g->head[i] = NULL;
    return g;
}

/* 添加有向边 u -> v */
void addEdge(Graph *g, int u, int v) {
    AdjNode *node = (AdjNode *)malloc(sizeof(AdjNode));
    node->vertex = v;
    node->next = g->head[u];
    g->head[u] = node;
}

/* ==================== 方法一: Kahn 算法 (BFS) ==================== */

int topoSortKahn(Graph *g, int result[]) {
    int V = g->numVertices;
    int inDegree[MAX_V] = {0};

    /* 计算所有节点的入度 */
    for (int u = 0; u < V; u++) {
        AdjNode *temp = g->head[u];
        while (temp) {
            inDegree[temp->vertex]++;
            temp = temp->next;
        }
    }

    /* 将所有入度为 0 的节点入队 */
    int queue[MAX_V], front = 0, rear = 0;
    for (int i = 0; i < V; i++) {
        if (inDegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    int count = 0; /* 已排序的节点数 */

    printf("Kahn 算法过程:\n");
    printf("  初始入度: ");
    for (int i = 0; i < V; i++) printf("%d:%d ", i, inDegree[i]);
    printf("\n");

    while (front < rear) {
        int u = queue[front++];
        result[count++] = u;

        /* 移除 u 的所有出边，更新入度 */
        AdjNode *temp = g->head[u];
        while (temp) {
            inDegree[temp->vertex]--;
            if (inDegree[temp->vertex] == 0) {
                queue[rear++] = temp->vertex;
            }
            temp = temp->next;
        }
    }

    /* 检测环: 如果排序的节点数 < V，则有环 */
    if (count != V) {
        printf("  警告: 图中存在环，无法完成拓扑排序!\n");
        return -1;
    }
    return count;
}

/* ==================== 方法二: DFS 方法 ==================== */

void dfsHelper(Graph *g, int u, bool visited[], int stack[], int *top) {
    visited[u] = true;

    AdjNode *temp = g->head[u];
    while (temp) {
        if (!visited[temp->vertex]) {
            dfsHelper(g, temp->vertex, visited, stack, top);
        }
        temp = temp->next;
    }

    /* 后序: 所有邻居处理完后，当前节点入栈 */
    stack[(*top)++] = u;
}

int topoSortDFS(Graph *g, int result[]) {
    int V = g->numVertices;
    bool visited[MAX_V] = {false};
    int stack[MAX_V];
    int top = 0;

    /* 对每个未访问的节点执行 DFS */
    for (int i = 0; i < V; i++) {
        if (!visited[i]) {
            dfsHelper(g, i, visited, stack, &top);
        }
    }

    /* 弹栈得到拓扑排序结果 (栈顶 = 最先完成的节点 = 排序最后) */
    for (int i = 0; i < top; i++) {
        result[i] = stack[top - 1 - i];
    }

    return top;
}

void freeGraph(Graph *g) {
    for (int i = 0; i < g->numVertices; i++) {
        AdjNode *temp = g->head[i];
        while (temp) {
            AdjNode *next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(g);
}

int main() {
    /*
     * 有向无环图 (DAG) - 课程依赖关系示例:
     *
     *   5 --> 0 <-- 4
     *   |           |
     *   v           v
     *   2 --> 3 --> 1
     *
     * 边: 5->0, 5->2, 4->0, 4->1, 2->3, 3->1
     *
     * 可能的拓扑排序:
     *   4 5 2 3 1 0
     *   5 4 2 3 1 0
     *   等等...
     */
    Graph *g = createGraph(6);
    addEdge(g, 5, 0);
    addEdge(g, 5, 2);
    addEdge(g, 4, 0);
    addEdge(g, 4, 1);
    addEdge(g, 2, 3);
    addEdge(g, 3, 1);

    printf("=== 拓扑排序 ===\n\n");
    printf("图的邻接表:\n");
    for (int i = 0; i < 6; i++) {
        printf("  %d -> ", i);
        AdjNode *temp = g->head[i];
        while (temp) {
            printf("%d ", temp->vertex);
            temp = temp->next;
        }
        printf("\n");
    }
    printf("\n");

    /* 方法一: Kahn (BFS) */
    int result1[MAX_V];
    int count1 = topoSortKahn(g, result1);
    if (count1 > 0) {
        printf("  拓扑排序 (Kahn/BFS): ");
        for (int i = 0; i < count1; i++) printf("%d ", result1[i]);
        printf("\n\n");
    }

    /* 方法二: DFS */
    int result2[MAX_V];
    int count2 = topoSortDFS(g, result2);
    printf("DFS 方法:\n");
    printf("  拓扑排序 (DFS): ");
    for (int i = 0; i < count2; i++) printf("%d ", result2[i]);
    printf("\n");

    freeGraph(g);
    return 0;
}
