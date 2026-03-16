================================================================================
快速选择算法 (Quick Select)
================================================================================

【问题定义】
在未排序的数组中找到第 k 大（或第 k 小）的元素。

例如: [3, 2, 1, 5, 6, 4], k=2
第 2 大的元素是 5

【核心思想】
基于快速排序的 Partition（分区）思想：
- 选择一个基准元素 pivot
- 将数组分为三部分：< pivot, = pivot, > pivot
- 根据 pivot 的位置，决定在哪一侧继续查找
- 与快排的区别：只递归一侧，不需要两侧都排序

【Partition 过程】
选择 pivot，将数组重排为：
  [小于 pivot 的元素] pivot [大于 pivot 的元素]

返回 pivot 的最终位置 p

【算法流程】

quickSelect(arr, left, right, k):
  1. 如果 left == right，返回 arr[left]

  2. 选择 pivot，执行 partition
     得到 pivot 的位置 p

  3. 判断 p 与 k 的关系：
     - 如果 p == k，找到答案，返回 arr[p]
     - 如果 p > k，在左侧继续查找
     - 如果 p < k，在右侧继续查找

【详细实现】

def partition(arr, left, right):
    """标准分区，返回 pivot 位置"""
    pivot = arr[right]
    i = left
    for j in range(left, right):
        if arr[j] <= pivot:
            arr[i], arr[j] = arr[j], arr[i]
            i += 1
    arr[i], arr[right] = arr[right], arr[i]
    return i

def quickSelect(arr, left, right, k):
    """找第 k 小的元素（k 从 0 开始）"""
    if left == right:
        return arr[left]

    # 分区
    pivotIndex = partition(arr, left, right)

    # 判断位置
    if k == pivotIndex:
        return arr[k]
    elif k < pivotIndex:
        return quickSelect(arr, left, pivotIndex - 1, k)
    else:
        return quickSelect(arr, pivotIndex + 1, right, k)

# 找第 k 大的元素
def findKthLargest(arr, k):
    n = len(arr)
    return quickSelect(arr, 0, n - 1, n - k)

# 找第 k 小的元素
def findKthSmallest(arr, k):
    n = len(arr)
    return quickSelect(arr, 0, n - 1, k - 1)

【示例演示】

数组: [3, 2, 1, 5, 6, 4]，找第 2 大（k=2）
转换为找第 n-k = 6-2 = 4 小（下标 4）

第1轮: left=0, right=5, k=4
  pivot = 4
  partition 后: [3, 2, 1, 4, 6, 5]
  pivotIndex = 3
  k > pivotIndex，在右侧查找

第2轮: left=4, right=5, k=4
  pivot = 5
  partition 后: [3, 2, 1, 4, 5, 6]
  pivotIndex = 4
  k == pivotIndex，找到答案！
  返回 arr[4] = 5

【时间复杂度】

平均情况: O(n)
  T(n) = T(n/2) + O(n)
       = O(n) + O(n/2) + O(n/4) + ...
       = O(2n) = O(n)

最坏情况: O(n²)
  每次 pivot 都是最小或最大元素
  T(n) = T(n-1) + O(n) = O(n²)

【空间复杂度】
O(1)，原地操作（不考虑递归栈）
递归深度平均 O(log n)，最坏 O(n)

【与快速排序的对比】
+------------------+------------------+------------------+
|     特性         |   Quick Select   |   Quick Sort     |
+------------------+------------------+------------------+
|  目标            |  找第 k 个元素   |  完全排序        |
|  递归            |  只递归一侧      |  递归两侧        |
|  平均时间        |     O(n)         |   O(n log n)     |
|  最坏时间        |     O(n²)        |     O(n²)        |
|  是否排序        |     否           |     是           |
+------------------+------------------+------------------+

【随机化优化】
避免最坏情况，随机选择 pivot：

import random

def randomPartition(arr, left, right):
    # 随机选择 pivot
    randomIndex = random.randint(left, right)
    arr[randomIndex], arr[right] = arr[right], arr[randomIndex]
    return partition(arr, left, right)

def quickSelectRandom(arr, left, right, k):
    if left == right:
        return arr[left]
    pivotIndex = randomPartition(arr, left, right)
    if k == pivotIndex:
        return arr[k]
    elif k < pivotIndex:
        return quickSelectRandom(arr, left, pivotIndex - 1, k)
    else:
        return quickSelectRandom(arr, pivotIndex + 1, right, k)

随机化后，期望时间复杂度为 O(n)

【三路划分优化】
处理大量重复元素：

def partition3way(arr, left, right):
    """三路划分: < pivot, = pivot, > pivot"""
    pivot = arr[right]
    lt = left       # < pivot 的右边界
    gt = right      # > pivot 的左边界
    i = left
    while i <= gt:
        if arr[i] < pivot:
            arr[lt], arr[i] = arr[i], arr[lt]
            lt += 1
            i += 1
        elif arr[i] > pivot:
            arr[i], arr[gt] = arr[gt], arr[i]
            gt -= 1
        else:
            i += 1
    return lt, gt

【应用场景】

1. 找中位数
   中位数 = 第 n/2 小的元素
   时间: O(n)，比排序 O(n log n) 更快

2. Top-K 问题
   找最大的 k 个元素
   方法1: Quick Select 找第 k 大，然后遍历
   方法2: 使用小顶堆，O(n log k)

3. 百分位数计算
   P95 延迟 = 第 0.95*n 小的元素

4. 数据分析
   快速找到分位数、四分位数

【与其他方法对比】

找第 k 大元素的方法:
+------------------+------------------+------------------+
|     方法         |    时间复杂度    |    空间复杂度    |
+------------------+------------------+------------------+
|  排序            |   O(n log n)     |     O(1)         |
|  Quick Select    |   O(n) 平均      |     O(1)         |
|  堆              |   O(n log k)     |     O(k)         |
|  计数排序        |   O(n + m)       |     O(m)         |
+------------------+------------------+------------------+

选择建议:
- k 很小: 用小顶堆 O(n log k)
- k 接近 n/2: 用 Quick Select O(n)
- 需要多次查询: 先排序 O(n log n)
- 数据范围小: 用计数排序 O(n + m)

【优缺点】
优点:
+ 平均 O(n) 时间，比排序快
+ 原地操作，空间 O(1)
+ 实现简单

缺点:
- 最坏 O(n²)（可随机化避免）
- 不稳定（会改变数组）
- 不适合多次查询（每次都要重新计算）
