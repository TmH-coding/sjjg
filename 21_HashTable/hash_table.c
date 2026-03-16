/*
 * ============================================================
 *  21. 哈希表（Hash Table）
 * ============================================================
 *
 * 【定义】
 *   哈希表是一种基于键值对的数据结构，通过哈希函数将键映射到数组下标，
 *   实现近似 O(1) 的查找、插入和删除。
 *
 * 【核心概念】
 *   1. 哈希函数: 将键转换为数组下标
 *      hash(key) = key % table_size
 *      好的哈希函数应均匀分布，减少冲突
 *
 *   2. 冲突处理:
 *      ┌─────────────────┬──────────────────────────────────┐
 *      │ 链地址法         │ 每个槽位挂一个链表               │
 *      │ (Chaining)      │ 冲突元素追加到链表               │
 *      ├─────────────────┼──────────────────────────────────┤
 *      │ 开放寻址法       │ 冲突时探测下一个空槽位           │
 *      │ (Open Addressing)│ 线性探测/二次探测/双重哈希       │
 *      └─────────────────┴──────────────────────────────────┘
 *
 * 【性能】
 *   平均: O(1) 查找/插入/删除
 *   最坏: O(n) 所有键冲突到同一位置
 *   负载因子 α = n/m (元素数/表大小), α 越大冲突越多
 *
 * 本文件实现: 链地址法 (Separate Chaining)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define TABLE_SIZE 10

/* ==================== 链表节点 ==================== */
typedef struct Entry {
    char key[50];
    int value;
    struct Entry *next;
} Entry;

/* ==================== 哈希表 ==================== */
typedef struct {
    Entry *buckets[TABLE_SIZE];
    int size; /* 当前元素数 */
} HashMap;

/* 哈希函数: 简单字符串哈希 */
unsigned int hash(const char *key) {
    unsigned int h = 0;
    while (*key) {
        h = h * 31 + *key; /* 31 是常用质数 */
        key++;
    }
    return h % TABLE_SIZE;
}

/* 创建哈希表 */
HashMap* createMap() {
    HashMap *map = (HashMap *)malloc(sizeof(HashMap));
    map->size = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
        map->buckets[i] = NULL;
    return map;
}

/* 插入/更新键值对 */
void put(HashMap *map, const char *key, int value) {
    unsigned int idx = hash(key);
    Entry *curr = map->buckets[idx];

    /* 查找是否已存在 */
    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            curr->value = value; /* 更新 */
            return;
        }
        curr = curr->next;
    }

    /* 不存在，头插法插入新节点 */
    Entry *newEntry = (Entry *)malloc(sizeof(Entry));
    strcpy(newEntry->key, key);
    newEntry->value = value;
    newEntry->next = map->buckets[idx];
    map->buckets[idx] = newEntry;
    map->size++;
}

/* 查找 */
bool get(HashMap *map, const char *key, int *value) {
    unsigned int idx = hash(key);
    Entry *curr = map->buckets[idx];

    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            *value = curr->value;
            return true;
        }
        curr = curr->next;
    }
    return false;
}

/* 删除 */
bool removeKey(HashMap *map, const char *key) {
    unsigned int idx = hash(key);
    Entry *curr = map->buckets[idx];
    Entry *prev = NULL;

    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            if (prev) prev->next = curr->next;
            else      map->buckets[idx] = curr->next;
            free(curr);
            map->size--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

/* 打印哈希表 */
void printMap(HashMap *map) {
    printf("  哈希表 (大小=%d, 容量=%d, 负载因子=%.2f):\n",
           map->size, TABLE_SIZE, (float)map->size / TABLE_SIZE);
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("    [%d]: ", i);
        Entry *curr = map->buckets[i];
        if (!curr) {
            printf("(空)");
        }
        while (curr) {
            printf("(\"%s\":%d)", curr->key, curr->value);
            if (curr->next) printf(" -> ");
            curr = curr->next;
        }
        printf("\n");
    }
}

/* 释放哈希表 */
void freeMap(HashMap *map) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry *curr = map->buckets[i];
        while (curr) {
            Entry *next = curr->next;
            free(curr);
            curr = next;
        }
    }
    free(map);
}

int main() {
    printf("============================================\n");
    printf("  哈希表 (Hash Table)\n");
    printf("============================================\n\n");

    HashMap *map = createMap();

    /* 插入 */
    printf("插入键值对:\n");
    put(map, "apple", 5);    printf("  put(\"apple\", 5)   hash=%u\n", hash("apple"));
    put(map, "banana", 3);   printf("  put(\"banana\", 3)  hash=%u\n", hash("banana"));
    put(map, "cherry", 8);   printf("  put(\"cherry\", 8)  hash=%u\n", hash("cherry"));
    put(map, "date", 2);     printf("  put(\"date\", 2)    hash=%u\n", hash("date"));
    put(map, "elderberry", 7);printf("  put(\"elderberry\", 7) hash=%u\n", hash("elderberry"));
    put(map, "fig", 4);      printf("  put(\"fig\", 4)     hash=%u\n", hash("fig"));

    printf("\n");
    printMap(map);

    /* 查找 */
    printf("\n查找:\n");
    int val;
    const char *keys[] = {"apple", "cherry", "grape"};
    for (int i = 0; i < 3; i++) {
        if (get(map, keys[i], &val))
            printf("  get(\"%s\") = %d\n", keys[i], val);
        else
            printf("  get(\"%s\") = 未找到\n", keys[i]);
    }

    /* 更新 */
    printf("\n更新 apple 的值: 5 -> 10\n");
    put(map, "apple", 10);
    get(map, "apple", &val);
    printf("  get(\"apple\") = %d\n", val);

    /* 删除 */
    printf("\n删除 banana:\n");
    removeKey(map, "banana");
    printMap(map);

    freeMap(map);
    return 0;
}
