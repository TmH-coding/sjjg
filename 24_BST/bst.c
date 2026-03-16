/*
 * ============================================================
 *  24. 二叉搜索树（Binary Search Tree, BST）
 * ============================================================
 *
 * 【定义】
 *   二叉搜索树是一种二叉树，满足:
 *   - 左子树所有节点的值 < 根节点的值
 *   - 右子树所有节点的值 > 根节点的值
 *   - 左右子树也分别是 BST
 *
 * 【核心操作】
 *   ┌──────────────┬──────────┬───────────┐
 *   │ 操作         │ 平均     │ 最坏      │
 *   ├──────────────┼──────────┼───────────┤
 *   │ 搜索         │ O(log n) │ O(n)      │
 *   │ 插入         │ O(log n) │ O(n)      │
 *   │ 删除         │ O(log n) │ O(n)      │
 *   │ 中序遍历     │ O(n)     │ O(n)      │
 *   └──────────────┴──────────┴───────────┘
 *   (最坏情况: 树退化为链表)
 *
 * 【四种遍历方式】
 *   前序 (Pre-order):  根 → 左 → 右
 *   中序 (In-order):   左 → 根 → 右  → 得到升序序列！
 *   后序 (Post-order): 左 → 右 → 根
 *   层序 (Level-order): BFS 逐层遍历
 *
 * 【删除节点的三种情况】
 *   1. 叶节点: 直接删除
 *   2. 只有一个子节点: 用子节点替代
 *   3. 有两个子节点: 用中序后继(右子树最小值)替代，再删除后继
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct BSTNode {
    int key;
    struct BSTNode *left, *right;
} BSTNode;

/* 创建新节点 */
BSTNode* newNode(int key) {
    BSTNode *node = (BSTNode *)malloc(sizeof(BSTNode));
    node->key = key;
    node->left = node->right = NULL;
    return node;
}

/* ==================== 插入 ==================== */
BSTNode* insert(BSTNode *root, int key) {
    if (root == NULL) return newNode(key);

    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    /* 相等则不插入（不允许重复） */
    return root;
}

/* ==================== 搜索 ==================== */
BSTNode* search(BSTNode *root, int key) {
    if (root == NULL || root->key == key)
        return root;

    if (key < root->key)
        return search(root->left, key);
    else
        return search(root->right, key);
}

/* ==================== 找最小值（最左节点） ==================== */
BSTNode* findMin(BSTNode *root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

/* ==================== 删除 ==================== */
BSTNode* deleteNode(BSTNode *root, int key) {
    if (root == NULL) return NULL;

    if (key < root->key) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->key) {
        root->right = deleteNode(root->right, key);
    } else {
        /* 找到要删除的节点 */
        if (root->left == NULL) {
            /* 情况1 & 2: 无左子树 */
            BSTNode *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            /* 情况2: 无右子树 */
            BSTNode *temp = root->left;
            free(root);
            return temp;
        }
        /* 情况3: 有两个子节点，用中序后继替代 */
        BSTNode *successor = findMin(root->right);
        root->key = successor->key;
        root->right = deleteNode(root->right, successor->key);
    }
    return root;
}

/* ==================== 遍历 ==================== */

void inorder(BSTNode *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

void preorder(BSTNode *root) {
    if (root == NULL) return;
    printf("%d ", root->key);
    preorder(root->left);
    preorder(root->right);
}

void postorder(BSTNode *root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->key);
}

/* 可视化打印 BST */
void printBST(BSTNode *root, int space) {
    if (root == NULL) return;
    space += 6;
    printBST(root->right, space);
    printf("\n");
    for (int i = 6; i < space; i++) printf(" ");
    printf("%d\n", root->key);
    printBST(root->left, space);
}

/* 释放 BST */
void freeBST(BSTNode *root) {
    if (root == NULL) return;
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}

int main() {
    printf("============================================\n");
    printf("  二叉搜索树 (BST)\n");
    printf("============================================\n\n");

    BSTNode *root = NULL;

    /* 插入 */
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 35, 45};
    int n = sizeof(keys) / sizeof(keys[0]);

    printf("依次插入: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", keys[i]);
        root = insert(root, keys[i]);
    }
    printf("\n\nBST 结构:");
    printBST(root, 0);

    /* 遍历 */
    printf("\n中序遍历 (升序): "); inorder(root);
    printf("\n前序遍历: ");        preorder(root);
    printf("\n后序遍历: ");        postorder(root);
    printf("\n");

    /* 搜索 */
    printf("\n搜索 40: %s\n", search(root, 40) ? "找到" : "未找到");
    printf("搜索 25: %s\n", search(root, 25) ? "找到" : "未找到");

    /* 删除 */
    printf("\n删除 30 (有两个子节点):");
    root = deleteNode(root, 30);
    printBST(root, 0);
    printf("\n中序遍历: "); inorder(root); printf("\n");

    freeBST(root);
    return 0;
}
