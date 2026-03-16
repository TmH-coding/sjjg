/*
 * ============================================================
 *  14. 克鲁斯卡尔算法（Kruskal's Algorithm）- Java 实现
 * ============================================================
 */

import java.util.*;

public class Kruskal {

    /* ==================== 并查集 ==================== */
    static int[] parent;
    static int[] rank;

    static void makeSet(int n) {
        parent = new int[n];
        rank = new int[n];
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 0;
        }
    }

    /** 查找 (路径压缩) */
    static int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    /** 合并 (按秩合并)，返回 true 表示合并成功 */
    static boolean union(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY) return false; // 已在同一集合

        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
        return true;
    }

    /* ==================== Kruskal 算法 ==================== */

    /**
     * Kruskal 算法求最小生成树
     *
     * @param edges     边列表, 每条边为 {src, dest, weight}
     * @param numVert   顶点数
     * @return MST 的边列表
     */
    public static List<int[]> kruskal(int[][] edges, int numVert) {
        // 第一步: 按权重排序
        Arrays.sort(edges, (a, b) -> a[2] - b[2]);

        // 第二步: 初始化并查集
        makeSet(numVert);

        List<int[]> mst = new ArrayList<>();
        int totalWeight = 0;

        System.out.println("按权重排序后的边:");
        for (int[] e : edges) {
            System.out.printf("  (%d -- %d) 权重: %d%n", e[0], e[1], e[2]);
        }
        System.out.println("\n选边过程:");

        // 第三步: 依次考虑每条边
        for (int[] edge : edges) {
            int u = edge[0], v = edge[1], w = edge[2];

            if (find(u) != find(v)) {
                union(u, v);
                mst.add(edge);
                totalWeight += w;
                System.out.printf("  选择边 (%d -- %d) 权重 %d  [不形成环]%n", u, v, w);

                if (mst.size() == numVert - 1) break;
            } else {
                System.out.printf("  跳过边 (%d -- %d) 权重 %d  [会形成环]%n", u, v, w);
            }
        }

        System.out.println("\nMST 总权重: " + totalWeight);
        return mst;
    }

    public static void main(String[] args) {
        int[][] edges = {
            {0, 1, 1},
            {0, 2, 5},
            {0, 3, 3},
            {1, 4, 6},
            {1, 5, 4},
            {2, 3, 2},
            {4, 5, 7},
            {2, 4, 8},
            {3, 5, 9}
        };
        int numVert = 6;

        System.out.println("=== Kruskal 最小生成树算法 ===\n");

        List<int[]> mst = kruskal(edges, numVert);

        System.out.println("\n最小生成树的边:");
        for (int[] e : mst) {
            System.out.printf("  %d -- %d  (权重 %d)%n", e[0], e[1], e[2]);
        }
    }
}
