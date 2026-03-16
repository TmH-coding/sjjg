/*
 * ============================================================
 *  26. A* 搜索算法（A-Star Search Algorithm）
 * ============================================================
 *
 * 【问题描述】
 *   在带权图（如网格地图）中找从起点到终点的最短路径。
 *   A* 是 Dijkstra 的改进版，加入了启发式函数引导搜索方向。
 *
 * 【核心思想】
 *   综合考虑两个因素:
 *   f(n) = g(n) + h(n)
 *   - g(n): 从起点到节点 n 的实际代价
 *   - h(n): 从节点 n 到终点的估计代价（启发式函数）
 *   - f(n): 经过节点 n 的路径的估计总代价
 *
 *   每次选 f(n) 最小的节点展开。
 *
 * 【启发式函数 h(n)】
 *   - 曼哈顿距离: |x1-x2| + |y1-y2|  (网格，只能上下左右)
 *   - 欧几里得距离: sqrt((x1-x2)² + (y1-y2)²)
 *   - 切比雪夫距离: max(|x1-x2|, |y1-y2|)  (可对角移动)
 *
 *   要求: h(n) <= 实际代价（可容许性），保证找到最优解
 *
 * 【A* vs Dijkstra vs BFS】
 *   ┌─────────┬──────────────────────────────────────┐
 *   │ BFS     │ h=0, 所有边权=1, 逐层展开            │
 *   │ Dijkstra│ h=0, 无启发, 按 g(n) 展开            │
 *   │ A*      │ h>0, 有启发, 按 f(n)=g(n)+h(n) 展开  │
 *   │ 贪心BFS │ g=0, 只按 h(n) 展开, 不保证最优       │
 *   └─────────┴──────────────────────────────────────┘
 *
 * 本文件: 在网格地图上用 A* 寻路 (C 实现)
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROWS 8
#define COLS 8
#define MAXN (ROWS * COLS)

/* 方向: 上下左右 */
int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

typedef struct {
    int row, col;
    int g;       /* 起点到此点的实际代价 */
    int h;       /* 启发式估计代价 */
    int f;       /* f = g + h */
    int parentR, parentC; /* 父节点坐标，用于回溯路径 */
} Node;

/* 简易最小堆 (按 f 值) */
Node openList[MAXN];
int openSize = 0;

void heapPush(Node n) {
    openList[openSize] = n;
    int i = openSize++;
    while (i > 0 && openList[i].f < openList[(i-1)/2].f) {
        Node tmp = openList[i]; openList[i] = openList[(i-1)/2]; openList[(i-1)/2] = tmp;
        i = (i-1)/2;
    }
}

Node heapPop() {
    Node min = openList[0];
    openList[0] = openList[--openSize];
    int i = 0;
    while (1) {
        int smallest = i, l = 2*i+1, r = 2*i+2;
        if (l < openSize && openList[l].f < openList[smallest].f) smallest = l;
        if (r < openSize && openList[r].f < openList[smallest].f) smallest = r;
        if (smallest == i) break;
        Node tmp = openList[i]; openList[i] = openList[smallest]; openList[smallest] = tmp;
        i = smallest;
    }
    return min;
}

/* 曼哈顿距离 */
int manhattan(int r1, int c1, int r2, int c2) {
    return abs(r1 - r2) + abs(c1 - c2);
}

void astarSearch(int grid[ROWS][COLS], int sr, int sc, int er, int ec) {
    bool closed[ROWS][COLS];
    int gVal[ROWS][COLS];
    int parentR[ROWS][COLS], parentC[ROWS][COLS];

    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++) {
            closed[i][j] = false;
            gVal[i][j] = 9999;
            parentR[i][j] = parentC[i][j] = -1;
        }

    openSize = 0;
    gVal[sr][sc] = 0;
    Node start = {sr, sc, 0, manhattan(sr, sc, er, ec), manhattan(sr, sc, er, ec), -1, -1};
    heapPush(start);

    int nodesExplored = 0;

    while (openSize > 0) {
        Node curr = heapPop();
        int r = curr.row, c = curr.col;

        if (closed[r][c]) continue;
        closed[r][c] = true;
        nodesExplored++;

        /* 到达终点 */
        if (r == er && c == ec) {
            printf("  找到路径! 探索了 %d 个节点\n", nodesExplored);
            printf("  路径代价: %d\n\n", gVal[r][c]);

            /* 回溯路径并标记 */
            char pathGrid[ROWS][COLS];
            for (int i = 0; i < ROWS; i++)
                for (int j = 0; j < COLS; j++)
                    pathGrid[i][j] = grid[i][j] == 1 ? '#' : '.';

            int pr = er, pc = ec;
            while (pr != -1 && pc != -1) {
                pathGrid[pr][pc] = '*';
                int tr = parentR[pr][pc], tc = parentC[pr][pc];
                pr = tr; pc = tc;
            }
            pathGrid[sr][sc] = 'S';
            pathGrid[er][ec] = 'E';

            printf("  路径地图 (S=起点, E=终点, *=路径, #=障碍):\n");
            for (int i = 0; i < ROWS; i++) {
                printf("    ");
                for (int j = 0; j < COLS; j++) printf("%c ", pathGrid[i][j]);
                printf("\n");
            }
            return;
        }

        /* 扩展邻居 */
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) continue;
            if (grid[nr][nc] == 1 || closed[nr][nc]) continue;

            int newG = gVal[r][c] + 1;
            if (newG < gVal[nr][nc]) {
                gVal[nr][nc] = newG;
                parentR[nr][nc] = r;
                parentC[nr][nc] = c;
                int h = manhattan(nr, nc, er, ec);
                Node neighbor = {nr, nc, newG, h, newG + h, r, c};
                heapPush(neighbor);
            }
        }
    }

    printf("  未找到路径!\n");
}

int main() {
    printf("============================================\n");
    printf("  A* 搜索算法\n");
    printf("============================================\n\n");

    /* 0 = 可通行, 1 = 障碍物 */
    int grid[ROWS][COLS] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 1, 0},
        {0, 0, 0, 1, 0, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 1, 0},
        {0, 0, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    printf("原始地图 (0=可通行, 1=障碍):\n");
    for (int i = 0; i < ROWS; i++) {
        printf("    ");
        for (int j = 0; j < COLS; j++) printf("%d ", grid[i][j]);
        printf("\n");
    }
    printf("\n起点: (0,0), 终点: (7,7)\n\n");

    astarSearch(grid, 0, 0, 7, 7);

    return 0;
}
