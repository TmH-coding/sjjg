================================================================================
LRU 缓存 (LRU Cache - Least Recently Used)
================================================================================

【核心思想】
LRU（最近最少使用）是一种缓存淘汰策略：
- 当缓存满时，淘汰最久未使用的数据
- 每次访问（读/写）都会更新该数据的使用时间
- 保留最近使用的数据，淘汰最久未使用的数据

【数据结构设计】
需要同时满足：
1. O(1) 时间查找元素 → HashMap
2. O(1) 时间删除元素 → 双向链表
3. O(1) 时间移动元素到最前 → 双向链表

组合方案：HashMap + 双向链表

结构图:
  HashMap: key → 链表节点

  双向链表（按使用时间排序）:
  head ⇄ [最近] ⇄ [次近] ⇄ ... ⇄ [最久] ⇄ tail
  (虚拟头)                              (虚拟尾)

【为什么需要双向链表？】
单向链表的问题：
- 删除节点需要找到前驱节点 → O(n)
- 双向链表可以直接通过节点找到前驱 → O(1)

【为什么需要 HashMap？】
只用链表的问题：
- 查找节点需要遍历 → O(n)
- HashMap 可以直接定位节点 → O(1)

【核心操作】

1. get(key):
   - 如果 key 不存在，返回 -1
   - 如果 key 存在：
     a) 从 HashMap 获取节点
     b) 将节点移到链表头部（标记为最近使用）
     c) 返回节点的值

2. put(key, value):
   - 如果 key 已存在：
     a) 更新节点的值
     b) 将节点移到链表头部
   - 如果 key 不存在：
     a) 创建新节点
     b) 插入到链表头部
     c) 加入 HashMap
     d) 如果超过容量，删除链表尾部节点（最久未使用）

【详细实现】

class Node:
    def __init__(self, key=0, value=0):
        self.key = key
        self.value = value
        self.prev = None
        self.next = None

class LRUCache:
    def __init__(self, capacity):
        self.capacity = capacity
        self.cache = {}  # key -> Node
        # 虚拟头尾节点
        self.head = Node()
        self.tail = Node()
        self.head.next = self.tail
        self.tail.prev = self.head

    def _add_to_head(self, node):
        """将节点添加到链表头部"""
        node.prev = self.head
        node.next = self.head.next
        self.head.next.prev = node
        self.head.next = node

    def _remove_node(self, node):
        """从链表中删除节点"""
        node.prev.next = node.next
        node.next.prev = node.prev

    def _move_to_head(self, node):
        """将节点移到链表头部"""
        self._remove_node(node)
        self._add_to_head(node)

    def _remove_tail(self):
        """删除链表尾部节点"""
        node = self.tail.prev
        self._remove_node(node)
        return node

    def get(self, key):
        if key not in self.cache:
            return -1
        node = self.cache[key]
        self._move_to_head(node)  # 标记为最近使用
        return node.value

    def put(self, key, value):
        if key in self.cache:
            # 更新已存在的节点
            node = self.cache[key]
            node.value = value
            self._move_to_head(node)
        else:
            # 创建新节点
            node = Node(key, value)
            self.cache[key] = node
            self._add_to_head(node)
            if len(self.cache) > self.capacity:
                # 超过容量，删除最久未使用的
                removed = self._remove_tail()
                del self.cache[removed.key]

【操作示例】

容量 = 2

初始状态:
  head ⇄ tail
  cache = {}

put(1, 1):
  head ⇄ [1:1] ⇄ tail
  cache = {1: Node(1,1)}

put(2, 2):
  head ⇄ [2:2] ⇄ [1:1] ⇄ tail
  cache = {1: Node(1,1), 2: Node(2,2)}

get(1):  返回 1
  head ⇄ [1:1] ⇄ [2:2] ⇄ tail  (1移到头部)

put(3, 3):  容量满，删除最久的2
  head ⇄ [3:3] ⇄ [1:1] ⇄ tail
  cache = {1: Node(1,1), 3: Node(3,3)}

get(2):  返回 -1 (已被淘汰)

put(4, 4):  容量满，删除最久的1
  head ⇄ [4:4] ⇄ [3:3] ⇄ tail
  cache = {3: Node(3,3), 4: Node(4,4)}

【时间复杂度】
+------------------+------------------+
|      操作        |    时间复杂度    |
+------------------+------------------+
|      get         |      O(1)        |
|      put         |      O(1)        |
+------------------+------------------+

【空间复杂度】
O(capacity)，存储 HashMap 和双向链表

【为什么是 O(1)？】
1. HashMap 查找: O(1)
2. 链表删除节点: O(1) (已知节点位置)
3. 链表插入节点: O(1) (插入头部)
4. 链表移动节点: O(1) (删除 + 插入)

【变体】

1. LFU Cache (Least Frequently Used)
   淘汰访问频率最低的元素
   需要维护频率信息

2. LRU-K
   考虑最近 K 次访问的时间
   更精确但更复杂

3. 2Q
   维护两个队列：FIFO 队列和 LRU 队列
   新数据先进 FIFO，再访问才进 LRU

【应用场景】

1. 操作系统页面置换
   - 内存不足时，淘汰最久未使用的页面
   - 减少缺页中断

2. 数据库缓冲池
   - 缓存热点数据页
   - MySQL InnoDB Buffer Pool

3. CPU 缓存
   - L1/L2/L3 缓存的替换策略
   - 提高缓存命中率

4. Web 缓存
   - 浏览器缓存
   - CDN 缓存
   - Redis 缓存淘汰策略

5. 文件系统
   - 磁盘缓存
   - 文件描述符缓存

【实际系统中的 LRU】

Redis 的近似 LRU:
- 不维护完整的访问顺序链表
- 随机采样 N 个 key，淘汰其中最久的
- 节省内存，性能更好

Linux 页面置换:
- 使用 Clock 算法（近似 LRU）
- 维护访问位，避免链表操作

【优缺点】
优点:
+ 实现简单，逻辑清晰
+ O(1) 时间复杂度
+ 符合局部性原理（最近用的可能再用）
+ 命中率较高

缺点:
- 空间开销大（HashMap + 链表）
- 不考虑访问频率（一次性数据会淘汰热点数据）
- 并发环境需要加锁
- 缓存污染问题（扫描大量数据）
