/*
 * ============================================================
 *  29. 树状数组（Binary Indexed Tree / Fenwick Tree）
 * ============================================================
 *
 * 【定义】
 *   树状数组是一种支持"单点修改"和"前缀查询"的数据结构。
 *   相比线段树更简洁，常数更小，但功能稍弱。
 *
 * 【核心原理 —— lowbit】
 *   lowbit(x) = x & (-x)，取 x 二进制最低位的 1
 *   例如: lowbit(6) = lowbit(110₂) = 010₂ = 2
 *
 *   tree[i] 存储的是原数组 [i - lowbit(i) + 1, i] 范围的和
 *
 * 【操作】
 *   - update(i, delta): 单点加值，O(log n)
 *     从 i 开始，每次 i += lowbit(i)
 *
 *   - query(i): 前缀和 [1, i]，O(log n)
 *     从 i 开始，每次 i -= lowbit(i)
 *
 *   - rangeQuery(l, r) = query(r) - query(l-1)
 *
 * 【树状数组结构示意】(下标从1开始)
 *
 *   tree[8] ─────────────────────────── 管辖 [1,8]
 *   tree[4] ─────────── 管辖 [1,4]
 *   tree[2] ──── 管辖 [1,2]
 *   tree[1]  管辖 [1,1]
 *   tree[3]       管辖 [3,3]
 *   tree[6] ──── 管辖 [5,6]
 *   tree[5]  管辖 [5,5]
 *   tree[7]       管辖 [7,7]
 *
 * 【vs 线段树】
 *   ┌──────────┬─────────────┬──────────────┐
 *   │          │ 树状数组     │ 线段树        │
 *   ├──────────┼─────────────┼──────────────┤
 *   │ 代码量   │ 极少         │ 较多          │
 *   │ 常数     │ 小           │ 较大          │
 *   │ 功能     │ 前缀类操作   │ 任意区间操作  │
 *   │ 区间修改 │ 需配合差分   │ 原生支持      │
 *   └──────────┴─────────────┴──────────────┘
 *
 * 时间: 建树 O(n log n)  单次查询/修改 O(log n)
 * 空间: O(n)
 */

#include <stdio.h>
#include <string.h>

#define MAXN 100005

int tree[MAXN];
int n;

int lowbit(int x) {
    return x & (-x);
}

/* 单点修改: arr[i] += delta (下标从 1 开始) */
void update(int i, int delta) {
    for (; i <= n; i += lowbit(i))
        tree[i] += delta;
}

/* 前缀查询: sum(arr[1..i]) */
int query(int i) {
    int sum = 0;
    for (; i > 0; i -= lowbit(i))
        sum += tree[i];
    return sum;
}

/* 区间查询: sum(arr[l..r]) */
int rangeQuery(int l, int r) {
    return query(r) - query(l - 1);
}

/* 从数组建树 */
void buildFromArray(int arr[], int size) {
    n = size;
    memset(tree, 0, sizeof(tree));
    for (int i = 1; i <= n; i++)
        update(i, arr[i]);
}

/* ================================================================
 * 案例: 逆序对计数
 *
 * 逆序对: i < j 但 arr[i] > arr[j]
 * 方法: 从右到左遍历，每个元素查询比它小的已插入元素数量
 * ================================================================ */
long long countInversions(int arr[], int size) {
    memset(tree, 0, sizeof(tree));
    n = size;
    long long inv = 0;

    /* 从右到左遍历 */
    for (int i = size - 1; i >= 0; i--) {
        /* 查询 [1, arr[i]-1] 范围内已插入的元素数 = 比 arr[i] 小的 */
        inv += query(arr[i] - 1);
        /* 将 arr[i] 插入 */
        update(arr[i], 1);
    }
    return inv;
}

int main() {
    printf("============================================\n");
    printf("  树状数组 (Fenwick Tree / BIT)\n");
    printf("============================================\n\n");

    /* 基本操作演示 */
    printf("【基本操作】\n");
    int arr[] = {0, 3, 2, -1, 6, 5, 4, -3, 3, 7, 2}; /* 1-indexed */
    n = 10;

    printf("  数组 (1-indexed): ");
    for (int i = 1; i <= n; i++) printf("%d ", arr[i]);
    printf("\n");

    buildFromArray(arr, n);

    printf("  前缀和 query(5) = %d  (3+2-1+6+5=15)\n", query(5));
    printf("  区间和 [3, 7] = %d  (-1+6+5+4-3=11)\n", rangeQuery(3, 7));

    printf("\n  修改: arr[4] += 10\n");
    update(4, 10);  /* arr[4] 从 6 变成 16 */
    printf("  修改后 query(5) = %d  (3+2-1+16+5=25)\n", query(5));
    printf("  修改后 [3, 7] = %d  (-1+16+5+4-3=21)\n", rangeQuery(3, 7));

    /* lowbit 演示 */
    printf("\n【lowbit 原理】\n");
    for (int i = 1; i <= 8; i++) {
        printf("  lowbit(%d) = %d, tree[%d] 管辖 [%d, %d]\n",
               i, lowbit(i), i, i - lowbit(i) + 1, i);
    }

    /* 逆序对计数 */
    printf("\n【案例: 逆序对计数】\n");
    int arr2[] = {5, 3, 4, 2, 1};
    int n2 = 5;
    printf("  数组: ");
    for (int i = 0; i < n2; i++) printf("%d ", arr2[i]);
    printf("\n");
    long long inv = countInversions(arr2, n2 + 1); /* 值域 [1, n2] */
    printf("  逆序对数: %lld\n", inv);
    printf("  逆序对: (5,3)(5,4)(5,2)(5,1)(3,2)(3,1)(4,2)(4,1)(2,1) = 9\n");

    return 0;
}
