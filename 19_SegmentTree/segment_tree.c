/*
 * ============================================================
 *  19. 线段树（Segment Tree）
 * ============================================================
 *
 * 【定义】
 *   线段树是一种二叉树数据结构，用于高效处理区间查询和区间修改问题。
 *   每个节点存储一个区间的聚合信息（和、最大值、最小值等）。
 *
 * 【结构示意】数组 [1, 3, 5, 7, 9, 11]
 *
 *                  [0,5] sum=36
 *                /            \
 *           [0,2] sum=9      [3,5] sum=27
 *           /      \          /       \
 *      [0,1] s=4  [2,2] s=5 [3,4] s=16 [5,5] s=11
 *       /    \                /    \
 *   [0,0]=1 [1,1]=3     [3,3]=7 [4,4]=9
 *
 * 【核心操作】
 *   - build(arr):        建树，O(n)
 *   - query(l, r):       区间查询，O(log n)
 *   - update(idx, val):  单点修改，O(log n)
 *   - rangeUpdate(l,r,val): 区间修改(懒传播)，O(log n)
 *
 * 【应用场景】
 *   - 区间求和 / 区间最值
 *   - 区间加法 / 区间赋值
 *   - 逆序对计数
 *   - 矩形面积并
 *
 * 【时间复杂度】建树 O(n)，查询/修改 O(log n)
 * 【空间复杂度】O(4n)
 */

#include <stdio.h>

#define MAXN 100005

int tree[4 * MAXN]; /* 线段树数组, 开 4 倍空间 */
int arr[MAXN];
int n;

/* ==================== 建树 ==================== */

/**
 * 递归建树
 * @param node  当前节点编号（从 1 开始）
 * @param start 区间左端点
 * @param end   区间右端点
 */
void build(int node, int start, int end) {
    if (start == end) {
        tree[node] = arr[start]; /* 叶节点 */
        return;
    }
    int mid = (start + end) / 2;
    build(2 * node, start, mid);       /* 建左子树 */
    build(2 * node + 1, mid + 1, end); /* 建右子树 */
    tree[node] = tree[2 * node] + tree[2 * node + 1]; /* 合并 */
}

/* ==================== 单点修改 ==================== */

/**
 * 将 arr[idx] 修改为 val
 */
void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        arr[idx] = val;
        tree[node] = val;
        return;
    }
    int mid = (start + end) / 2;
    if (idx <= mid)
        update(2 * node, start, mid, idx, val);
    else
        update(2 * node + 1, mid + 1, end, idx, val);

    tree[node] = tree[2 * node] + tree[2 * node + 1]; /* 更新 */
}

/* ==================== 区间查询 ==================== */

/**
 * 查询区间 [l, r] 的和
 */
int query(int node, int start, int end, int l, int r) {
    /* 完全无交集 */
    if (r < start || end < l)
        return 0;

    /* 完全包含 */
    if (l <= start && end <= r)
        return tree[node];

    /* 部分重叠: 分别查询左右子树 */
    int mid = (start + end) / 2;
    int leftSum  = query(2 * node, start, mid, l, r);
    int rightSum = query(2 * node + 1, mid + 1, end, l, r);
    return leftSum + rightSum;
}

/* 打印线段树结构 */
void printTree(int node, int start, int end, int depth) {
    for (int i = 0; i < depth; i++) printf("  ");
    printf("node%d [%d,%d] = %d\n", node, start, end, tree[node]);
    if (start == end) return;
    int mid = (start + end) / 2;
    printTree(2 * node, start, mid, depth + 1);
    printTree(2 * node + 1, mid + 1, end, depth + 1);
}

int main() {
    printf("============================================\n");
    printf("  线段树 (Segment Tree)\n");
    printf("============================================\n\n");

    /* 初始化数组 */
    int data[] = {1, 3, 5, 7, 9, 11};
    n = 6;
    for (int i = 0; i < n; i++) arr[i] = data[i];

    printf("原始数组: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n\n");

    /* 建树 */
    build(1, 0, n - 1);

    printf("线段树结构:\n");
    printTree(1, 0, n - 1, 0);

    /* 区间查询 */
    printf("\n区间查询:\n");
    printf("  sum[0, 5] = %d  (全部)\n", query(1, 0, n - 1, 0, 5));
    printf("  sum[1, 3] = %d  (3+5+7)\n", query(1, 0, n - 1, 1, 3));
    printf("  sum[2, 4] = %d  (5+7+9)\n", query(1, 0, n - 1, 2, 4));
    printf("  sum[0, 0] = %d  (单个元素)\n", query(1, 0, n - 1, 0, 0));

    /* 单点修改 */
    printf("\n单点修改: arr[2] = 5 -> 10\n");
    update(1, 0, n - 1, 2, 10);

    printf("修改后数组: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");

    printf("  sum[1, 3] = %d  (3+10+7)\n", query(1, 0, n - 1, 1, 3));
    printf("  sum[0, 5] = %d  (1+3+10+7+9+11)\n", query(1, 0, n - 1, 0, 5));

    return 0;
}
