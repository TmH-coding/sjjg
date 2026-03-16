/*
 * ============================================================
 *  30. LRU 缓存（Least Recently Used Cache）
 * ============================================================
 *
 * 【问题描述】
 *   设计一个固定容量的缓存，当缓存满时，淘汰最近最少使用的元素。
 *   要求 get 和 put 操作都是 O(1)。
 *
 * 【核心数据结构】
 *   哈希表 + 双向链表
 *
 *   ┌──────────────────────────────────────────────┐
 *   │  哈希表: key -> 链表节点指针   (O(1) 查找)    │
 *   │  双向链表: 按使用时间排序       (O(1) 增删移) │
 *   │                                              │
 *   │  链表头 ←→ 最近使用 ←→ ... ←→ 最久未用 ←→ 链表尾│
 *   └──────────────────────────────────────────────┘
 *
 * 【操作】
 *   get(key):
 *     - 命中: 将节点移到链表头，返回值
 *     - 未命中: 返回 -1
 *
 *   put(key, value):
 *     - key 已存在: 更新值，移到链表头
 *     - key 不存在:
 *       - 未满: 创建节点，插入链表头，加入哈希表
 *       - 已满: 删除链表尾节点(LRU)，再插入新节点
 *
 * 【时间复杂度】get / put 均为 O(1)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 1024

/* ==================== 双向链表节点 ==================== */
typedef struct DLNode {
    int key, value;
    struct DLNode *prev, *next;
} DLNode;

/* ==================== 哈希表 (简化版) ==================== */
typedef struct HashEntry {
    int key;
    DLNode *node;
    struct HashEntry *next;
} HashEntry;

/* ==================== LRU Cache ==================== */
typedef struct {
    int capacity;
    int size;
    DLNode *head; /* 哨兵头 */
    DLNode *tail; /* 哨兵尾 */
    HashEntry *hashTable[HASH_SIZE];
} LRUCache;

DLNode* createDLNode(int key, int value) {
    DLNode *node = (DLNode *)malloc(sizeof(DLNode));
    node->key = key; node->value = value;
    node->prev = node->next = NULL;
    return node;
}

unsigned int hashKey(int key) {
    return ((unsigned int)key) % HASH_SIZE;
}

LRUCache* lruCreate(int capacity) {
    LRUCache *cache = (LRUCache *)calloc(1, sizeof(LRUCache));
    cache->capacity = capacity;
    cache->size = 0;
    /* 创建哨兵节点 */
    cache->head = createDLNode(0, 0);
    cache->tail = createDLNode(0, 0);
    cache->head->next = cache->tail;
    cache->tail->prev = cache->head;
    return cache;
}

/* 将节点插入链表头部 (head 之后) */
void addToHead(LRUCache *cache, DLNode *node) {
    node->next = cache->head->next;
    node->prev = cache->head;
    cache->head->next->prev = node;
    cache->head->next = node;
}

/* 从链表中移除节点 */
void removeNode(DLNode *node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

/* 移动节点到链表头 */
void moveToHead(LRUCache *cache, DLNode *node) {
    removeNode(node);
    addToHead(cache, node);
}

/* 移除尾部节点(LRU) 并返回 */
DLNode* removeTail(LRUCache *cache) {
    DLNode *node = cache->tail->prev;
    removeNode(node);
    return node;
}

/* 哈希表操作 */
void hashPut(LRUCache *cache, int key, DLNode *node) {
    unsigned int idx = hashKey(key);
    HashEntry *entry = (HashEntry *)malloc(sizeof(HashEntry));
    entry->key = key; entry->node = node;
    entry->next = cache->hashTable[idx];
    cache->hashTable[idx] = entry;
}

DLNode* hashGet(LRUCache *cache, int key) {
    unsigned int idx = hashKey(key);
    HashEntry *entry = cache->hashTable[idx];
    while (entry) {
        if (entry->key == key) return entry->node;
        entry = entry->next;
    }
    return NULL;
}

void hashRemove(LRUCache *cache, int key) {
    unsigned int idx = hashKey(key);
    HashEntry *entry = cache->hashTable[idx], *prev = NULL;
    while (entry) {
        if (entry->key == key) {
            if (prev) prev->next = entry->next;
            else cache->hashTable[idx] = entry->next;
            free(entry);
            return;
        }
        prev = entry; entry = entry->next;
    }
}

/* ==================== LRU 核心操作 ==================== */

int lruGet(LRUCache *cache, int key) {
    DLNode *node = hashGet(cache, key);
    if (node == NULL) return -1; /* 未命中 */
    moveToHead(cache, node);      /* 移到最近使用 */
    return node->value;
}

void lruPut(LRUCache *cache, int key, int value) {
    DLNode *node = hashGet(cache, key);
    if (node != NULL) {
        node->value = value;
        moveToHead(cache, node);
        return;
    }
    /* 新建节点 */
    DLNode *newN = createDLNode(key, value);
    hashPut(cache, key, newN);
    addToHead(cache, newN);
    cache->size++;

    /* 超过容量，淘汰尾部 (LRU) */
    if (cache->size > cache->capacity) {
        DLNode *lru = removeTail(cache);
        hashRemove(cache, lru->key);
        free(lru);
        cache->size--;
    }
}

int main() {
    printf("============================================\n");
    printf("  LRU 缓存\n");
    printf("============================================\n\n");

    LRUCache *cache = lruCreate(3); /* 容量为 3 */
    printf("创建 LRU 缓存, 容量=3\n\n");

    printf("put(1, 100)\n"); lruPut(cache, 1, 100);
    printf("put(2, 200)\n"); lruPut(cache, 2, 200);
    printf("put(3, 300)\n"); lruPut(cache, 3, 300);
    printf("  缓存: [3:300, 2:200, 1:100] (最近->最久)\n\n");

    printf("get(1) = %d  (1 变为最近使用)\n", lruGet(cache, 1));
    printf("  缓存: [1:100, 3:300, 2:200]\n\n");

    printf("put(4, 400)  (容量满, 淘汰 LRU=2)\n"); lruPut(cache, 4, 400);
    printf("  缓存: [4:400, 1:100, 3:300]\n\n");

    printf("get(2) = %d  (已被淘汰)\n", lruGet(cache, 2));
    printf("get(3) = %d\n", lruGet(cache, 3));
    printf("get(4) = %d\n", lruGet(cache, 4));

    return 0;
}
