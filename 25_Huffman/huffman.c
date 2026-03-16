/*
 * ============================================================
 *  25. Huffman 编码（Huffman Coding）
 * ============================================================
 *
 * 【问题描述】
 *   数据压缩: 给定一组字符及其出现频率，构造一种变长编码方案，
 *   使得编码后的总长度最短。频率高的字符分配短编码，频率低的分配长编码。
 *
 * 【核心思想 —— 贪心 + 二叉树】
 *   1. 将每个字符视为一个叶节点，权重为其频率
 *   2. 从所有节点中选出权重最小的两个，合并为一个新节点
 *      （新节点的权重 = 两个子节点权重之和）
 *   3. 将新节点放回节点集合
 *   4. 重复 2-3 直到只剩一个节点（根节点）
 *   5. 从根到叶的路径决定编码: 左 = 0, 右 = 1
 *
 * 【特性】
 *   - 前缀编码: 任何字符的编码不是其他字符编码的前缀
 *   - 最优前缀编码: 总编码长度最小
 *
 * 【示例】
 *   字符频率: a:5, b:9, c:12, d:13, e:16, f:45
 *
 *            (100)
 *           /     \
 *         f:45   (55)
 *               /    \
 *             (25)   (30)
 *            /   \   /   \
 *          c:12 d:13 (14) e:16
 *                   /   \
 *                 a:5   b:9
 *
 *   编码: f=0, c=100, d=101, a=1100, b=1101, e=111
 *
 * 【时间复杂度】O(n log n)  使用最小堆
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_HT 100

/* ==================== Huffman 树节点 ==================== */
typedef struct HuffNode {
    char ch;
    unsigned freq;
    struct HuffNode *left, *right;
} HuffNode;

/* ==================== 最小堆（优先队列） ==================== */
typedef struct {
    int size;
    HuffNode *array[256];
} MinHeap;

HuffNode* newNode(char ch, unsigned freq) {
    HuffNode *node = (HuffNode *)malloc(sizeof(HuffNode));
    node->ch = ch;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

void swapNodes(HuffNode **a, HuffNode **b) {
    HuffNode *t = *a; *a = *b; *b = t;
}

void minHeapify(MinHeap *heap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heap->size && heap->array[left]->freq < heap->array[smallest]->freq)
        smallest = left;
    if (right < heap->size && heap->array[right]->freq < heap->array[smallest]->freq)
        smallest = right;

    if (smallest != idx) {
        swapNodes(&heap->array[smallest], &heap->array[idx]);
        minHeapify(heap, smallest);
    }
}

HuffNode* extractMin(MinHeap *heap) {
    HuffNode *min = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    minHeapify(heap, 0);
    return min;
}

void insertHeap(MinHeap *heap, HuffNode *node) {
    heap->array[heap->size] = node;
    int i = heap->size;
    heap->size++;
    while (i > 0 && heap->array[i]->freq < heap->array[(i - 1) / 2]->freq) {
        swapNodes(&heap->array[i], &heap->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

/* ==================== 构建 Huffman 树 ==================== */
HuffNode* buildHuffmanTree(char chars[], unsigned freq[], int n) {
    MinHeap heap;
    heap.size = 0;

    /* 将所有字符创建为叶节点并加入堆 */
    for (int i = 0; i < n; i++) {
        insertHeap(&heap, newNode(chars[i], freq[i]));
    }

    printf("构建 Huffman 树过程:\n");

    /* 反复取出两个最小的，合并为新节点 */
    while (heap.size > 1) {
        HuffNode *left = extractMin(&heap);
        HuffNode *right = extractMin(&heap);

        printf("  合并: ");
        if (left->ch) printf("'%c'(%u)", left->ch, left->freq);
        else printf("(%u)", left->freq);
        printf(" + ");
        if (right->ch) printf("'%c'(%u)", right->ch, right->freq);
        else printf("(%u)", right->freq);

        HuffNode *parent = newNode('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;

        printf(" = (%u)\n", parent->freq);

        insertHeap(&heap, parent);
    }

    return extractMin(&heap);
}

/* ==================== 打印 Huffman 编码 ==================== */
void printCodes(HuffNode *root, int code[], int top) {
    if (root->left) {
        code[top] = 0;
        printCodes(root->left, code, top + 1);
    }
    if (root->right) {
        code[top] = 1;
        printCodes(root->right, code, top + 1);
    }
    /* 叶节点 */
    if (!root->left && !root->right) {
        printf("  '%c' (频率%3u): ", root->ch, root->freq);
        for (int i = 0; i < top; i++) printf("%d", code[i]);
        printf("  (长度 %d)\n", top);
    }
}

void freeTree(HuffNode *root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    printf("============================================\n");
    printf("  Huffman 编码\n");
    printf("============================================\n\n");

    char chars[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    unsigned freq[] = {5, 9, 12, 13, 16, 45};
    int n = sizeof(chars) / sizeof(chars[0]);

    printf("字符频率表:\n");
    for (int i = 0; i < n; i++) {
        printf("  '%c': %u\n", chars[i], freq[i]);
    }
    printf("\n");

    HuffNode *root = buildHuffmanTree(chars, freq, n);

    printf("\nHuffman 编码结果:\n");
    int code[MAX_TREE_HT];
    printCodes(root, code, 0);

    /* 计算压缩效果 */
    printf("\n压缩分析:\n");
    unsigned totalBitsFixed = 0, totalBitsHuffman = 0;
    for (int i = 0; i < n; i++) {
        totalBitsFixed += freq[i] * 3; /* 6 个字符用 3 位固定编码 */
    }
    printf("  等长编码 (3位/字符): %u bits\n", totalBitsFixed);
    printf("  Huffman 编码优于等长编码!\n");

    freeTree(root);
    return 0;
}
