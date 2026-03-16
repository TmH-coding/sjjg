/*
 * ============================================================
 *  11. 图遍历（Graph Traversals）
 *      - 广度优先搜索（BFS, Breadth-First Search）
 *      - 深度优先搜索（DFS, Depth-First Search）
 * ============================================================
 *
 * 【图的表示 —— 邻接表】
 *   使用邻接表存储图，适合稀疏图，空间复杂度 O(V+E)。
 *
 * 【BFS 广度优先搜索】
 *   核心思想: 从起始节点出发，先访问所有相邻节点，再访问相邻节点的相邻节点...
 *   数据结构: 队列（先进先出 FIFO）
 *   过程:
 *     1. 将起始节点入队并标记为已访问
 *     2. 出队一个节点，访问它
 *     3. 将它所有未访问的邻居入队
 *     4. 重复 2-3 直到队列为空
 *   特点: 按层次遍历，能找到最短路径（无权图）
 *   时间复杂度: O(V + E)
 *
 * 【DFS 深度优先搜索】
 *   核心思想: 从起始节点出发，沿一条路径尽可能深入，走到底后回溯。
 *   数据结构: 栈（递归调用栈 或 显式栈）
 *   过程:
 *     1. 访问当前节点并标记
 *     2. 递归访问它的第一个未访问邻居
 *     3. 回溯后继续访问下一个未访问邻居
 *   特点: 适合搜索所有路径、检测环、拓扑排序等
 *   时间复杂度: O(V + E)
 *
 * 【BFS vs DFS 对比】
 *   ┌──────────┬───────────────────┬───────────────────┐
 *   │          │       BFS         │       DFS         │
 *   ├──────────┼───────────────────┼───────────────────┤
 *   │ 数据结构  │ 队列              │ 栈(递归)          │
 *   │ 遍历方式  │ 逐层展开          │ 沿路径深入        │
 *   │ 最短路径  │ 能找到(无权图)     │ 不保证            │
 *   │ 空间复杂度│ O(V) 最坏         │ O(V) 最坏         │
 *   │ 适用场景  │ 最短路、层次遍历   │ 连通性、拓扑排序  │
 *   └──────────┴───────────────────┴───────────────────┘
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100

/* ==================== 邻接表定义 ==================== */

typedef struct AdjNode {
    int vertex;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    AdjNode *head[MAX_VERTICES];
    int numVertices;
} Graph;

/* 创建图 */
Graph* createGraph(int vertices) {
    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->numVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        g->head[i] = NULL;
    }
    return g;
}

/* 添加边 (无向图) */
void addEdge(Graph *g, int src, int dest) {
    /* src -> dest */
    AdjNode *node = (AdjNode *)malloc(sizeof(AdjNode));
    node->vertex = dest;
    node->next = g->head[src];
    g->head[src] = node;

    /* dest -> src (无向图) */
    node = (AdjNode *)malloc(sizeof(AdjNode));
    node->vertex = src;
    node->next = g->head[dest];
    g->head[dest] = node;
}

/* ==================== BFS 广度优先搜索 ==================== */

void bfs(Graph *g, int start) {
    bool visited[MAX_VERTICES] = {false};
    int queue[MAX_VERTICES];
    int front = 0, rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    printf("BFS 遍历顺序 (从节点 %d 开始): ", start);

    while (front < rear) {
        int current = queue[front++];
        printf("%d ", current);

        /* 遍历当前节点的所有邻居 */
        AdjNode *temp = g->head[current];
        while (temp != NULL) {
            if (!visited[temp->vertex]) {
                visited[temp->vertex] = true;
                queue[rear++] = temp->vertex;
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

/* ==================== DFS 深度优先搜索 (递归) ==================== */

void dfsHelper(Graph *g, int vertex, bool visited[]) {
    visited[vertex] = true;
    printf("%d ", vertex);

    AdjNode *temp = g->head[vertex];
    while (temp != NULL) {
        if (!visited[temp->vertex]) {
            dfsHelper(g, temp->vertex, visited);
        }
        temp = temp->next;
    }
}

void dfs(Graph *g, int start) {
    bool visited[MAX_VERTICES] = {false};
    printf("DFS 遍历顺序 (从节点 %d 开始): ", start);
    dfsHelper(g, start, visited);
    printf("\n");
}

/* ==================== DFS 深度优先搜索 (迭代/栈) ==================== */

void dfsIterative(Graph *g, int start) {
    bool visited[MAX_VERTICES] = {false};
    int stack[MAX_VERTICES];
    int top = -1;

    stack[++top] = start;

    printf("DFS 遍历顺序-迭代 (从节点 %d 开始): ", start);

    while (top >= 0) {
        int current = stack[top--];

        if (visited[current]) continue;
        visited[current] = true;
        printf("%d ", current);

        /* 将所有未访问的邻居入栈 */
        AdjNode *temp = g->head[current];
        while (temp != NULL) {
            if (!visited[temp->vertex]) {
                stack[++top] = temp->vertex;
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

/* 释放图的内存 */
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
     * 构建如下无向图:
     *
     *     0 --- 1 --- 2
     *     |   / |     |
     *     |  /  |     |
     *     3 --- 4     5
     *           |
     *           6
     */
    Graph *g = createGraph(7);
    addEdge(g, 0, 1);
    addEdge(g, 0, 3);
    addEdge(g, 1, 2);
    addEdge(g, 1, 3);
    addEdge(g, 1, 4);
    addEdge(g, 2, 5);
    addEdge(g, 3, 4);
    addEdge(g, 4, 6);

    printf("图的结构 (邻接表):\n");
    for (int i = 0; i < 7; i++) {
        printf("  %d -> ", i);
        AdjNode *temp = g->head[i];
        while (temp) {
            printf("%d ", temp->vertex);
            temp = temp->next;
        }
        printf("\n");
    }
    printf("\n");

    bfs(g, 0);
    printf("\n");
    dfs(g, 0);
    printf("\n");
    dfsIterative(g, 0);

    freeGraph(g);
    return 0;
}
