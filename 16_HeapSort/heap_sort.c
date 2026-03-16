/*
 * ============================================================
 *  16. 堆排序与优先队列（Heap Sort & Priority Queue）
 * ============================================================
 *
 * 【堆（Heap）的定义】
 *   堆是一棵完全二叉树，满足堆性质:
 *   - 最大堆: 父节点 >= 子节点（堆顶是最大值）
 *   - 最小堆: 父节点 <= 子节点（堆顶是最小值）
 *
 * 【数组表示完全二叉树】
 *   对于下标 i（从 0 开始）:
 *   - 父节点:   (i - 1) / 2
 *   - 左子节点: 2 * i + 1
 *   - 右子节点: 2 * i + 2
 *
 * 【堆排序原理】
 *   1. 建堆（Build Max Heap）: 将无序数组调整为最大堆  O(n)
 *   2. 排序: 反复将堆顶（最大值）与末尾交换，缩小堆，再调整  O(n log n)
 *
 *         建堆过程 (自底向上):
 *         [4, 10, 3, 5, 1]
 *             4                    4                   10
 *            / \       sift       / \       sift      /  \
 *          10   3     ------>   10   3     ------>   5    3
 *          / \                  / \                  / \
 *         5   1                5   1                4   1
 *
 * 【堆排序特点】
 *   时间: O(n log n) 最好/平均/最坏 都是
 *   空间: O(1) 原地排序
 *   不稳定
 *
 * 【优先队列】
 *   基于堆实现，支持:
 *   - insert(x):     插入元素，O(log n)
 *   - extractMax():  取出最大元素，O(log n)
 *   - peek():        查看堆顶，O(1)
 */

#include <stdio.h>

void swap(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

/* ==================== 堆的核心操作 ==================== */

/**
 * 下沉操作（Sift Down / Heapify）
 * 将 arr[i] 下沉到正确位置，维护最大堆性质
 * @param arr  数组
 * @param n    堆的大小
 * @param i    要下沉的节点下标
 */
void siftDown(int arr[], int n, int i) {
    int largest = i;
    int left  = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        siftDown(arr, n, largest); /* 递归下沉 */
    }
}

/**
 * 上浮操作（Sift Up）
 * 将 arr[i] 上浮到正确位置（用于插入）
 */
void siftUp(int arr[], int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (arr[i] > arr[parent]) {
            swap(&arr[i], &arr[parent]);
            i = parent;
        } else {
            break;
        }
    }
}

/* ==================== 堆排序 ==================== */

void heapSort(int arr[], int n) {
    /* 第一步: 建最大堆 (从最后一个非叶节点开始下沉) */
    /* 最后一个非叶节点的下标: n/2 - 1 */
    for (int i = n / 2 - 1; i >= 0; i--) {
        siftDown(arr, n, i);
    }

    /* 第二步: 逐个取出堆顶 */
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]); /* 堆顶(最大值)与末尾交换 */
        siftDown(arr, i, 0);    /* 对缩小后的堆调整 */
    }
}

/* ==================== 优先队列（最大堆） ==================== */

typedef struct {
    int data[1000];
    int size;
} PriorityQueue;

void pqInit(PriorityQueue *pq) {
    pq->size = 0;
}

void pqInsert(PriorityQueue *pq, int val) {
    pq->data[pq->size] = val;
    siftUp(pq->data, pq->size);
    pq->size++;
}

int pqExtractMax(PriorityQueue *pq) {
    int maxVal = pq->data[0];
    pq->size--;
    pq->data[0] = pq->data[pq->size];
    siftDown(pq->data, pq->size, 0);
    return maxVal;
}

int pqPeek(PriorityQueue *pq) {
    return pq->data[0];
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    printf("============================================\n");
    printf("  堆排序 & 优先队列\n");
    printf("============================================\n\n");

    /* 堆排序演示 */
    printf("【堆排序】\n");
    int arr[] = {12, 11, 13, 5, 6, 7, 3, 1};
    int n = sizeof(arr) / sizeof(arr[0]);
    printf("  排序前: "); printArray(arr, n);
    heapSort(arr, n);
    printf("  排序后: "); printArray(arr, n);

    /* 优先队列演示 */
    printf("\n【优先队列 (最大堆)】\n");
    PriorityQueue pq;
    pqInit(&pq);

    int vals[] = {3, 7, 1, 9, 5, 4};
    printf("  依次插入: ");
    for (int i = 0; i < 6; i++) {
        printf("%d ", vals[i]);
        pqInsert(&pq, vals[i]);
    }
    printf("\n  当前堆顶(最大值): %d\n", pqPeek(&pq));

    printf("  依次取出最大值: ");
    while (pq.size > 0) {
        printf("%d ", pqExtractMax(&pq));
    }
    printf("\n");

    return 0;
}
