/*
 * ============================================================
 *  17. 回溯算法（Backtracking）
 * ============================================================
 *
 * 【核心思想】
 *   系统地搜索所有可能的解，当发现当前路径不可能得到解时，
 *   "回溯"到上一步，尝试其他选择。本质是带剪枝的深度优先搜索。
 *
 * 【回溯模板】
 *   void backtrack(路径, 选择列表) {
 *       if (满足结束条件) {
 *           记录结果;
 *           return;
 *       }
 *       for (选择 in 选择列表) {
 *           做选择;       // 将选择加入路径
 *           backtrack(路径, 选择列表);
 *           撤销选择;     // 回溯，移除选择
 *       }
 *   }
 *
 * 【与暴力搜索的区别】
 *   回溯 = 暴力搜索 + 剪枝
 *   通过判断当前状态是否有可能达到目标，提前排除不可能的分支。
 *
 * 【经典应用】
 *   - N 皇后问题
 *   - 全排列
 *   - 子集/组合
 *   - 数独求解
 *   - 迷宫问题
 *
 * 本文件演示: N皇后、全排列、子集生成
 */

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

/* ================================================================
 * 案例 1: N 皇后问题（N-Queens）
 *
 * 在 N×N 的棋盘上放置 N 个皇后，使得它们互不攻击:
 * 任意两个皇后不在同一行、同一列、同一对角线。
 *
 * 策略: 逐行放置，每行放一个皇后，用回溯尝试每一列。
 *
 * 剪枝条件:
 *   - 同列冲突: col[j] 已被占用
 *   - 主对角线冲突: diag1[row - col + N - 1] 已被占用
 *   - 副对角线冲突: diag2[row + col] 已被占用
 * ================================================================ */

#define MAX_N 20

int queens[MAX_N];         /* queens[row] = col，第 row 行皇后在第 col 列 */
bool colUsed[MAX_N];       /* 列是否被占用 */
bool diag1Used[2 * MAX_N]; /* 主对角线 (row - col + N - 1) */
bool diag2Used[2 * MAX_N]; /* 副对角线 (row + col) */
int nQueensSolutions;

void printBoard(int n) {
    for (int i = 0; i < n; i++) {
        printf("    ");
        for (int j = 0; j < n; j++) {
            printf("%c ", queens[i] == j ? 'Q' : '.');
        }
        printf("\n");
    }
    printf("\n");
}

void solveNQueens(int row, int n, bool printAll) {
    if (row == n) {
        nQueensSolutions++;
        if (printAll || nQueensSolutions <= 2) {
            printf("  解 %d:\n", nQueensSolutions);
            printBoard(n);
        }
        return;
    }

    for (int col = 0; col < n; col++) {
        int d1 = row - col + n - 1;
        int d2 = row + col;

        /* 剪枝: 检查是否冲突 */
        if (colUsed[col] || diag1Used[d1] || diag2Used[d2])
            continue;

        /* 做选择 */
        queens[row] = col;
        colUsed[col] = diag1Used[d1] = diag2Used[d2] = true;

        /* 递归下一行 */
        solveNQueens(row + 1, n, printAll);

        /* 撤销选择（回溯） */
        colUsed[col] = diag1Used[d1] = diag2Used[d2] = false;
    }
}

/* ================================================================
 * 案例 2: 全排列（Permutations）
 *
 * 给定 n 个不同的数，生成所有排列。
 * n 个数的全排列共 n! 种。
 * ================================================================ */

int permResult[10];
bool permUsed[10];
int permCount;

void permute(int arr[], int n, int depth) {
    if (depth == n) {
        permCount++;
        printf("  [");
        for (int i = 0; i < n; i++) {
            printf("%d%s", permResult[i], i < n - 1 ? ", " : "");
        }
        printf("]\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        if (permUsed[i]) continue; /* 剪枝: 已使用 */

        permResult[depth] = arr[i]; /* 做选择 */
        permUsed[i] = true;

        permute(arr, n, depth + 1); /* 递归 */

        permUsed[i] = false;        /* 撤销选择 */
    }
}

/* ================================================================
 * 案例 3: 子集生成（Subsets）
 *
 * 给定 n 个不同的数，生成所有子集（幂集）。
 * n 个数共 2^n 个子集。
 *
 * 对于每个元素，有两个选择: 选 或 不选。
 * ================================================================ */

int subsetBuf[10];
int subsetCount;

void subsets(int arr[], int n, int start, int depth) {
    /* 每个节点都是一个子集 */
    subsetCount++;
    printf("  {");
    for (int i = 0; i < depth; i++) {
        printf("%d%s", subsetBuf[i], i < depth - 1 ? ", " : "");
    }
    printf("}\n");

    for (int i = start; i < n; i++) {
        subsetBuf[depth] = arr[i]; /* 做选择 */
        subsets(arr, n, i + 1, depth + 1); /* 递归 */
        /* 自动回溯: depth 不变，下一个循环覆盖 */
    }
}

int main() {
    printf("============================================\n");
    printf("    回溯算法 (Backtracking) 演示\n");
    printf("============================================\n\n");

    /* --- 案例 1: N 皇后 --- */
    printf("【案例 1: N 皇后问题 (N=4)】\n");
    int n = 4;
    memset(colUsed, false, sizeof(colUsed));
    memset(diag1Used, false, sizeof(diag1Used));
    memset(diag2Used, false, sizeof(diag2Used));
    nQueensSolutions = 0;
    solveNQueens(0, n, true);
    printf("  %d 皇后共有 %d 个解\n", n, nQueensSolutions);

    printf("\n  8 皇后解的数量: ");
    n = 8;
    memset(colUsed, false, sizeof(colUsed));
    memset(diag1Used, false, sizeof(diag1Used));
    memset(diag2Used, false, sizeof(diag2Used));
    nQueensSolutions = 0;
    solveNQueens(0, n, false);
    printf("%d\n", nQueensSolutions);

    /* --- 案例 2: 全排列 --- */
    printf("\n【案例 2: 全排列】\n");
    int arr2[] = {1, 2, 3};
    printf("  数组 [1, 2, 3] 的全排列:\n");
    memset(permUsed, false, sizeof(permUsed));
    permCount = 0;
    permute(arr2, 3, 0);
    printf("  共 %d 种排列\n", permCount);

    /* --- 案例 3: 子集 --- */
    printf("\n【案例 3: 子集生成】\n");
    int arr3[] = {1, 2, 3};
    printf("  数组 [1, 2, 3] 的所有子集:\n");
    subsetCount = 0;
    subsets(arr3, 3, 0, 0);
    printf("  共 %d 个子集\n", subsetCount);

    return 0;
}
