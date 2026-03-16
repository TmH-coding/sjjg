/*
 * ============================================================
 *  10. 凸包算法（Convex Hull）—— Graham 扫描法 - Java 实现
 * ============================================================
 */

import java.util.*;

public class ConvexHull {

    static double cross(double[] O, double[] A, double[] B) {
        return (A[0] - O[0]) * (B[1] - O[1]) - (A[1] - O[1]) * (B[0] - O[0]);
    }

    static double distSq(double[] a, double[] b) {
        return (a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]);
    }

    /**
     * Graham 扫描法求凸包
     *
     * @param points 输入点集，每个点为 {x, y}
     * @return 凸包顶点列表（逆时针顺序）
     */
    public static List<double[]> grahamScan(double[][] points) {
        int n = points.length;
        if (n < 3) {
            return Arrays.asList(points);
        }

        // 第一步: 找基准点
        int minIdx = 0;
        for (int i = 1; i < n; i++) {
            if (points[i][1] < points[minIdx][1] ||
                (points[i][1] == points[minIdx][1] && points[i][0] < points[minIdx][0])) {
                minIdx = i;
            }
        }
        double[] temp = points[0];
        points[0] = points[minIdx];
        points[minIdx] = temp;

        final double[] pivot = points[0];

        // 第二步: 按极角排序
        Arrays.sort(points, 1, n, (a, b) -> {
            double v = cross(pivot, a, b);
            if (v > 0) return -1;
            if (v < 0) return 1;
            return Double.compare(distSq(pivot, a), distSq(pivot, b));
        });

        // 第三步: Graham 扫描
        Deque<double[]> stack = new ArrayDeque<>();
        stack.push(points[0]);
        stack.push(points[1]);
        stack.push(points[2]);

        for (int i = 3; i < n; i++) {
            while (stack.size() > 1) {
                double[] top = stack.pop();
                double[] secondTop = stack.peek();
                if (cross(secondTop, top, points[i]) > 0) {
                    stack.push(top);
                    break;
                }
                // 右转或共线，弹出 top
            }
            stack.push(points[i]);
        }

        // 栈中元素即为凸包（逆时针），转为 List 并反转为正确顺序
        List<double[]> hull = new ArrayList<>(stack);
        Collections.reverse(hull);
        return hull;
    }

    public static void main(String[] args) {
        double[][] points = {
            {0, 3}, {1, 1}, {2, 2}, {4, 4},
            {0, 0}, {1, 2}, {3, 1}, {3, 3}
        };

        System.out.println("输入点集:");
        for (double[] p : points) {
            System.out.printf("  (%.0f, %.0f)%n", p[0], p[1]);
        }

        List<double[]> hull = grahamScan(points);

        System.out.println("\n凸包顶点 (逆时针顺序):");
        for (double[] p : hull) {
            System.out.printf("  (%.0f, %.0f)%n", p[0], p[1]);
        }
        System.out.println("凸包顶点数: " + hull.size());
    }
}
