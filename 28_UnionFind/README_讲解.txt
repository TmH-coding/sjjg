================================================================================
并查集 (Union-Find / Disjoint Set)
================================================================================

【核心思想】
并查集是一种用于管理不相交集合的数据结构，支持两个核心操作：
1. Find（查询）：确定某个元素属于哪个集合
2. Union（合并）：将两个集合合并为一个集合

核心问题：快速判断两个元素是否属于同一个集合。

【数据结构】
使用树形结构，每个集合用一棵树表示：
- 每个元素有一个父节点指针
- 树的根节点是集合的代表元素
- 初始时每个元素自成一个集合（自己是自己的父节点）

初始化:
  parent[i] = i  (每个元素的父节点是自己)
  rank[i] = 0    (每棵树的高度为0)

【Find 操作 + 路径压缩】

基本 Find:
  find(x):
    while parent[x] != x:
      x = parent[x]
    return x

路径压缩（Path Compression）:
  find(x):
    if parent[x] != x:
      parent[x] = find(parent[x])  // 递归压缩
    return parent[x]

路径压缩图示:
  压缩前:           压缩后:
    1                  1
    |                / | \
    2               2  3  4
    |
    3
    |
    4

  find(4) 后，3 和 4 直接指向根节点 1

【Union 操作 + 按秩合并】

基本 Union:
  union(x, y):
    rootX = find(x)
    rootY = find(y)
    if rootX != rootY:
      parent[rootX] = rootY

按秩合并（Union by Rank）:
  union(x, y):
    rootX = find(x)
    rootY = find(y)
    if rootX == rootY: return
    if rank[rootX] < rank[rootY]:
      parent[rootX] = rootY
    elif rank[rootX] > rank[rootY]:
      parent[rootY] = rootX
    else:
      parent[rootY] = rootX
      rank[rootX] += 1

按秩合并图示:
  矮树挂到高树下面，保持平衡:

  rank=2    rank=1
    1         4        合并后:    1 (rank=2)
   / \        |                  / | \
  2   3       5                 2  3  4
                                      |
                                      5

【时间复杂度】

+------------------+------------------+------------------+
|     优化方式     |   find 复杂度    |  union 复杂度    |
+------------------+------------------+------------------+
|  无优化          |     O(n)         |     O(n)         |
|  路径压缩        |  均摊 O(log n)   |  均摊 O(log n)   |
|  按秩合并        |     O(log n)     |     O(log n)     |
|  两者同时使用    |  均摊 O(α(n))    |  均摊 O(α(n))    |
+------------------+------------------+------------------+

α(n) 是阿克曼函数的反函数，增长极其缓慢。
对于实际可能遇到的任何输入大小，α(n) ≤ 4。
因此可以认为是近似 O(1) 的。

阿克曼函数增长速度:
  A(0, n) = n + 1
  A(1, n) = n + 2
  A(2, n) = 2n + 3
  A(3, n) ≈ 2^(n+3) - 3
  A(4, n) ≈ 2^2^2^... (n+3个2)

其反函数 α(n) 增长极其缓慢:
  α(1) = 0
  α(4) = 1
  α(64) = 2
  α(2^65536) = 4

【完整实现】

class UnionFind:
    def __init__(self, n):
        self.parent = list(range(n))
        self.rank = [0] * n
        self.count = n  // 连通分量个数

    def find(self, x):
        if self.parent[x] != x:
            self.parent[x] = self.find(self.parent[x])
        return self.parent[x]

    def union(self, x, y):
        rootX = self.find(x)
        rootY = self.find(y)
        if rootX == rootY:
            return False  // 已经在同一集合
        if self.rank[rootX] < self.rank[rootY]:
            self.parent[rootX] = rootY
        elif self.rank[rootX] > self.rank[rootY]:
            self.parent[rootY] = rootX
        else:
            self.parent[rootY] = rootX
            self.rank[rootX] += 1
        self.count -= 1
        return True

    def connected(self, x, y):
        return self.find(x) == self.find(y)

【示例演示】

初始状态（6个元素，各自独立）:
  {0} {1} {2} {3} {4} {5}
  parent: [0, 1, 2, 3, 4, 5]
  count = 6

执行 union(0, 1):
  {0, 1} {2} {3} {4} {5}
  parent: [0, 0, 2, 3, 4, 5]
  count = 5

执行 union(2, 3):
  {0, 1} {2, 3} {4} {5}
  parent: [0, 0, 2, 2, 4, 5]
  count = 4

执行 union(0, 3):
  {0, 1, 2, 3} {4} {5}
  parent: [0, 0, 0, 2, 4, 5]  (路径压缩后)
  count = 3

查询 connected(1, 3):
  find(1) = 0, find(3) = 0 → 返回 True

【经典应用】

1. 图的连通性判断
   问题: 给定 n 个节点和若干边，判断图是否连通
   解法: 依次合并边的两端，最终检查 count == 1

2. Kruskal 最小生成树
   过程: 边按权重排序，依次加入不形成环的边
   并查集判断: union(u, v) 返回 False 说明会形成环

3. 最早的朋友关系
   问题: 给定一系列带时间戳的朋友关系，何时所有人成为朋友
   解法: 按时间合并，count == 1 时即为答案

4. 账户合并
   问题: 不同账户可能属于同一人，合并相同的
   解法: 以共同邮箱为纽带进行合并

5. 岛屿数量
   问题: 二维网格中计算岛屿数量
   解法: 将相邻的陆地格子合并

6. 等式方程满足性
   问题: 判断 a==b, b==c, a!=c 是否矛盾
   解法: 先合并等式，再检查不等式

【变体】

1. 带权并查集:
   - 边上有权重信息
   - find 时累加路径权重
   - 应用: 食物链问题、汇率转换

2. 可撤销并查集:
   - 支持撤销最近的合并操作
   - 使用按秩合并（不用路径压缩）+ 栈记录操作

3. 可持久化并查集:
   - 支持查询历史版本
   - 使用可持久化数组

【优缺点】
优点:
+ 代码简单，易于实现
+ 近似 O(1) 的操作，效率极高
+ 适合处理动态连通性问题

缺点:
- 不支持删除操作（不能拆分集合）
- 路径压缩后无法恢复原树结构
- 不支持查询两节点间的路径
