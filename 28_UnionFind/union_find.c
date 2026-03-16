/*
 * ============================================================
 *  28. 并查集（Union-Find / Disjoint Set Union）
 * ============================================================
 *
 * 【定义】
 *   并查集是一种管理"不相交集合"的数据结构，支持两种操作:
 *   - Find(x):  查找 x 所属集合的代表元素（根）
 *   - Union(x,y): 合并 x 和 y 所在的集合
 *
 * 【两大优化】
 *   1. 路径压缩 (Path Compression):
 *      Find 时，将沿途所有节点直接指向根，扁平化树结构
 *      find(x) { if (parent[x]!=x) parent[x]=find(parent[x]); return parent[x]; }
 *
 *   2. 按秩合并 (Union by Rank):
 *      合并时，将矮树挂到高树下，保持树的高度尽可能小
 *
 * 【时间复杂度】
 *   两种优化同时使用: 单次操作接近 O(1)
 *   精确为 O(α(n))，α 是反阿克曼函数，增长极慢
 *
 * 【经典应用】
 *   - 连通分量检测
 *   - Kruskal 最小生成树
 *   - 社交网络朋友圈
 *   - 等价类划分
 *   - 网格中的岛屿数量
 *
 * 本文件: 完整并查集 + 三个应用案例
 */

#include <stdio.h>
#include <stdbool.h>

#define MAXN 1000

int parent[MAXN];
int rnk[MAXN]; /* rank: 树的高度上界 */
int setSize[MAXN]; /* 每个集合的大小 */
int numSets;       /* 当前集合数量 */

/* 初始化: 每个元素是自己的集合 */
void init(int n) {
    numSets = n;
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rnk[i] = 0;
        setSize[i] = 1;
    }
}

/* 查找 (路径压缩) */
int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]); /* 路径压缩 */
    return parent[x];
}

/* 合并 (按秩合并)，返回是否成功合并 */
bool unite(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);
    if (rootX == rootY) return false; /* 已在同一集合 */

    /* 按秩合并 */
    if (rnk[rootX] < rnk[rootY]) {
        parent[rootX] = rootY;
        setSize[rootY] += setSize[rootX];
    } else if (rnk[rootX] > rnk[rootY]) {
        parent[rootY] = rootX;
        setSize[rootX] += setSize[rootY];
    } else {
        parent[rootY] = rootX;
        setSize[rootX] += setSize[rootY];
        rnk[rootX]++;
    }
    numSets--;
    return true;
}

/* 查询是否在同一集合 */
bool connected(int x, int y) {
    return find(x) == find(y);
}

/* 获取 x 所在集合的大小 */
int getSize(int x) {
    return setSize[find(x)];
}

/* ================================================================
 * 案例 1: 社交网络 - 朋友圈数量
 * ================================================================ */
void friendCircles() {
    printf("【案例 1: 朋友圈数量】\n");
    /*
     * 6 个人 (0-5)，朋友关系:
     * 0-1, 1-2, 3-4
     * 则有 3 个朋友圈: {0,1,2}, {3,4}, {5}
     */
    init(6);
    int friends[][2] = {{0,1}, {1,2}, {3,4}};
    int n = 3;

    for (int i = 0; i < n; i++) {
        unite(friends[i][0], friends[i][1]);
        printf("  连接 %d 和 %d\n", friends[i][0], friends[i][1]);
    }

    printf("  朋友圈数量: %d\n", numSets);
    printf("  0 和 2 是否同一圈: %s\n", connected(0, 2) ? "是" : "否");
    printf("  0 和 3 是否同一圈: %s\n", connected(0, 3) ? "是" : "否");
    printf("  0 所在圈的大小: %d\n\n", getSize(0));
}

/* ================================================================
 * 案例 2: 网格中的岛屿数量
 *
 * 1 表示陆地，0 表示水。连通的陆地构成一个岛屿。
 * ================================================================ */
void countIslands() {
    printf("【案例 2: 岛屿数量】\n");
    int grid[4][5] = {
        {1, 1, 0, 0, 0},
        {1, 1, 0, 0, 1},
        {0, 0, 0, 1, 1},
        {0, 0, 0, 0, 0}
    };
    int rows = 4, cols = 5;

    printf("  网格:\n");
    for (int i = 0; i < rows; i++) {
        printf("    ");
        for (int j = 0; j < cols; j++) printf("%d ", grid[i][j]);
        printf("\n");
    }

    /* 初始化: 只对陆地创建集合 */
    init(rows * cols);
    int landCount = 0;

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (grid[i][j] == 1) landCount++;

    numSets = landCount; /* 初始每个陆地是独立岛屿 */

    int dr[] = {0, 1};
    int dc[] = {1, 0};

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == 0) continue;
            for (int d = 0; d < 2; d++) {
                int ni = i + dr[d], nj = j + dc[d];
                if (ni < rows && nj < cols && grid[ni][nj] == 1) {
                    unite(i * cols + j, ni * cols + nj);
                }
            }
        }
    }

    /* 统计陆地集合数 */
    int islands = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (grid[i][j] == 1 && find(i * cols + j) == i * cols + j)
                islands++;

    printf("  岛屿数量: %d\n\n", islands);
}

/* ================================================================
 * 案例 3: 检测无向图中的环
 *
 * 如果两个节点已在同一集合，再加边就会形成环。
 * ================================================================ */
void detectCycle() {
    printf("【案例 3: 检测图中的环】\n");
    int edges[][2] = {{0,1}, {1,2}, {2,3}, {3,0}};
    int numEdges = 4, numVert = 4;
    init(numVert);

    for (int i = 0; i < numEdges; i++) {
        int u = edges[i][0], v = edges[i][1];
        if (connected(u, v)) {
            printf("  添加边 (%d,%d): 检测到环!\n", u, v);
        } else {
            unite(u, v);
            printf("  添加边 (%d,%d): 无环\n", u, v);
        }
    }
}

int main() {
    printf("============================================\n");
    printf("  并查集 (Union-Find)\n");
    printf("============================================\n\n");

    friendCircles();
    countIslands();
    detectCycle();

    return 0;
}
