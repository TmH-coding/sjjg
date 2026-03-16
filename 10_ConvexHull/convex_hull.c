/*
 * ============================================================
 *  10. 凸包算法（Convex Hull）—— Graham 扫描法
 * ============================================================
 *
 * 【问题描述】
 *   给定平面上 n 个点，找出能包含所有点的最小凸多边形（凸包）。
 *   凸包的顶点是这些点的子集，凸包上的所有内角都小于 180°。
 *
 * 【Graham 扫描法核心思想】
 *   1. 找到 y 坐标最小的点（若相同取 x 最小），作为基准点 P0
 *   2. 将其余点按相对于 P0 的极角排序（逆时针）
 *   3. 用一个栈来维护凸包:
 *      - 依次处理排好序的每个点
 *      - 如果新加入的点使得路径"右转"（不是逆时针），则弹出栈顶
 *      - 否则将该点入栈
 *   4. 栈中剩下的点就是凸包的顶点
 *
 * 【判断转向 —— 叉积】
 *   对于三个点 A, B, C:
 *   cross = (B.x - A.x) * (C.y - A.y) - (B.y - A.y) * (C.x - A.x)
 *   - cross > 0: 逆时针（左转）
 *   - cross = 0: 共线
 *   - cross < 0: 顺时针（右转）
 *
 * 【时间复杂度】O(n log n)  主要是排序的时间
 * 【空间复杂度】O(n)
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

/* 基准点（y 最小，x 最小） */
Point pivot;

/* 计算叉积 (OA × OB) */
double cross(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

/* 计算两点距离的平方 */
double distSq(Point a, Point b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

/* 比较函数: 按极角排序 */
int compare(const void *a, const void *b) {
    Point *p1 = (Point *)a;
    Point *p2 = (Point *)b;

    double v = cross(pivot, *p1, *p2);
    if (v > 0) return -1;  /* p1 极角更小，排在前面 */
    if (v < 0) return 1;
    /* 共线时，距离近的排前面 */
    double d1 = distSq(pivot, *p1);
    double d2 = distSq(pivot, *p2);
    return (d1 < d2) ? -1 : 1;
}

/* Graham 扫描法求凸包
 * 参数: points[] 输入点集, n 点的数量
 *       hull[]   输出凸包顶点
 * 返回: 凸包顶点数
 */
int grahamScan(Point points[], int n, Point hull[]) {
    if (n < 3) {
        for (int i = 0; i < n; i++) hull[i] = points[i];
        return n;
    }

    /* 第一步: 找基准点 (y 最小，x 最小) */
    int minIdx = 0;
    for (int i = 1; i < n; i++) {
        if (points[i].y < points[minIdx].y ||
            (points[i].y == points[minIdx].y && points[i].x < points[minIdx].x)) {
            minIdx = i;
        }
    }
    /* 将基准点交换到 points[0] */
    Point temp = points[0];
    points[0] = points[minIdx];
    points[minIdx] = temp;
    pivot = points[0];

    /* 第二步: 按极角排序 (从 points[1] 开始) */
    qsort(points + 1, n - 1, sizeof(Point), compare);

    /* 第三步: Graham 扫描 */
    int top = 0;
    hull[top++] = points[0];
    hull[top++] = points[1];
    hull[top++] = points[2];

    for (int i = 3; i < n; i++) {
        /* 如果栈顶两点和新点构成右转或共线，弹出栈顶 */
        while (top > 1 && cross(hull[top - 2], hull[top - 1], points[i]) <= 0) {
            top--;
        }
        hull[top++] = points[i];
    }

    return top;
}

int main() {
    Point points[] = {
        {0, 3}, {1, 1}, {2, 2}, {4, 4},
        {0, 0}, {1, 2}, {3, 1}, {3, 3}
    };
    int n = sizeof(points) / sizeof(points[0]);

    printf("输入点集:\n");
    for (int i = 0; i < n; i++) {
        printf("  (%.0f, %.0f)\n", points[i].x, points[i].y);
    }

    Point hull[n];
    int hullSize = grahamScan(points, n, hull);

    printf("\n凸包顶点 (逆时针顺序):\n");
    for (int i = 0; i < hullSize; i++) {
        printf("  (%.0f, %.0f)\n", hull[i].x, hull[i].y);
    }
    printf("凸包顶点数: %d\n", hullSize);

    return 0;
}
