/*
 * ============================================================
 *  20. Prim 最小生成树算法 - Java 实现（优先队列优化版）
 * ============================================================
 */

import java.util.*;

public class Prim {

    /**
     * Prim 算法 (优先队列优化)
     * 时间: O(E log V)
     *
     * @param adjList 邻接表, adjList[u] = list of {v, weight}
     * @param V       顶点数
     */
    public static void prim(List<int[]>[] adjList, int V) {
        int[] key = new int[V];       // 到 MST 的最小边权
        int[] parent = new int[V];    // 父节点
        boolean[] inMST = new boolean[V];

        Arrays.fill(key, Integer.MAX_VALUE);
        Arrays.fill(parent, -1);
        key[0] = 0;

        // 优先队列: {key, vertex}
        PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> a[0] - b[0]);
        pq.offer(new int[]{0, 0});

        int totalWeight = 0;
        System.out.println("  Prim 算法过程:");

        while (!pq.isEmpty()) {
            int[] curr = pq.poll();
            int u = curr[1];

            if (inMST[u]) continue;
            inMST[u] = true;
            totalWeight += key[u];

            if (parent[u] != -1) {
                System.out.printf("    加入顶点 %d, 边 (%d -- %d) 权重 %d%n",
                        u, parent[u], u, key[u]);
            } else {
                System.out.printf("    起始顶点 %d%n", u);
            }

            for (int[] edge : adjList[u]) {
                int v = edge[0], w = edge[1];
                if (!inMST[v] && w < key[v]) {
                    key[v] = w;
                    parent[v] = u;
                    pq.offer(new int[]{w, v});
                }
            }
        }

        System.out.println("\n  MST 的边:");
        for (int i = 1; i < V; i++) {
            System.out.printf("    %d -- %d  (权重 %d)%n", parent[i], i, key[i]);
        }
        System.out.println("  MST 总权重: " + totalWeight);
    }

    @SuppressWarnings("unchecked")
    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  Prim 最小生成树 (Java)");
        System.out.println("============================================\n");

        int V = 6;
        List<int[]>[] adj = new ArrayList[V];
        for (int i = 0; i < V; i++) adj[i] = new ArrayList<>();

        // 无向图边
        int[][] edges = {{0,1,1},{0,2,5},{0,3,3},{1,5,4},{2,3,2},{2,5,8},{3,5,9},{4,1,6},{4,5,7}};
        for (int[] e : edges) {
            adj[e[0]].add(new int[]{e[1], e[2]});
            adj[e[1]].add(new int[]{e[0], e[2]});
        }

        prim(adj, V);
    }
}
