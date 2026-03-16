/*
 * ============================================================
 *  13. Dijkstra 算法 & Bellman-Ford 算法 - Java 实现
 * ============================================================
 */

import java.util.*;

public class DijkstraBellmanFord {

    static final int INF = 99999;

    /* ==================== Dijkstra 算法 (优先队列优化) ==================== */

    /**
     * Dijkstra 算法 —— 使用优先队列 (最小堆) 优化
     * 时间复杂度: O((V + E) log V)
     *
     * @param adjList 邻接表, adjList.get(u) = list of {v, weight}
     * @param src     源点
     * @param V       顶点数
     */
    public static void dijkstra(List<int[]>[] adjList, int src, int V) {
        int[] dist = new int[V];
        int[] parent = new int[V];
        Arrays.fill(dist, INF);
        Arrays.fill(parent, -1);
        dist[src] = 0;

        // 优先队列: {距离, 顶点}
        PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> a[0] - b[0]);
        pq.offer(new int[]{0, src});

        while (!pq.isEmpty()) {
            int[] curr = pq.poll();
            int d = curr[0], u = curr[1];

            // 如果已经找到更短路径，跳过
            if (d > dist[u]) continue;

            // 松弛所有邻居
            for (int[] edge : adjList[u]) {
                int v = edge[0], w = edge[1];
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.offer(new int[]{dist[v], v});
                }
            }
        }

        // 输出结果
        System.out.printf("=== Dijkstra 算法 (源点: %d) ===%n", src);
        System.out.printf("%-6s %-10s %s%n", "顶点", "最短距离", "路径");
        for (int i = 0; i < V; i++) {
            System.out.printf("%-6d %-10s ", i, dist[i] == INF ? "INF" : dist[i]);
            System.out.println(buildPath(parent, src, i));
        }
    }

    /* ==================== Bellman-Ford 算法 ==================== */

    /**
     * Bellman-Ford 算法
     * 时间复杂度: O(V * E)
     * 可处理负权边，可检测负权环
     */
    public static void bellmanFord(int[][] edges, int src, int V) {
        int[] dist = new int[V];
        int[] parent = new int[V];
        Arrays.fill(dist, INF);
        Arrays.fill(parent, -1);
        dist[src] = 0;

        // V-1 次松弛
        for (int i = 0; i < V - 1; i++) {
            boolean updated = false;
            for (int[] edge : edges) {
                int u = edge[0], v = edge[1], w = edge[2];
                if (dist[u] != INF && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    updated = true;
                }
            }
            if (!updated) break; // 提前终止优化
        }

        // 检测负权环
        boolean hasNegCycle = false;
        for (int[] edge : edges) {
            int u = edge[0], v = edge[1], w = edge[2];
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                hasNegCycle = true;
                break;
            }
        }

        // 输出结果
        System.out.printf("%n=== Bellman-Ford 算法 (源点: %d) ===%n", src);
        if (hasNegCycle) {
            System.out.println("检测到负权环! 最短路径无意义。");
            return;
        }
        System.out.printf("%-6s %-10s %s%n", "顶点", "最短距离", "路径");
        for (int i = 0; i < V; i++) {
            System.out.printf("%-6d %-10s ", i, dist[i] == INF ? "INF" : dist[i]);
            System.out.println(buildPath(parent, src, i));
        }
    }

    /** 构建路径字符串 */
    private static String buildPath(int[] parent, int src, int dest) {
        if (dest == src) return String.valueOf(src);
        if (parent[dest] == -1) return "不可达";

        List<Integer> path = new ArrayList<>();
        int curr = dest;
        while (curr != -1) {
            path.add(curr);
            curr = parent[curr];
        }
        Collections.reverse(path);
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < path.size(); i++) {
            sb.append(path.get(i));
            if (i < path.size() - 1) sb.append(" -> ");
        }
        return sb.toString();
    }

    @SuppressWarnings("unchecked")
    public static void main(String[] args) {
        int V = 5;

        // ========= Dijkstra 测试 =========
        List<int[]>[] adjList = new ArrayList[V];
        for (int i = 0; i < V; i++) adjList[i] = new ArrayList<>();

        adjList[0].add(new int[]{1, 10});
        adjList[0].add(new int[]{2, 5});
        adjList[1].add(new int[]{2, 3});
        adjList[1].add(new int[]{3, 1});
        adjList[2].add(new int[]{3, 2});
        adjList[3].add(new int[]{4, 7});

        dijkstra(adjList, 0, V);

        // ========= Bellman-Ford 测试 (含负权边) =========
        int[][] edges = {
            {0, 1, 6},
            {0, 2, 7},
            {1, 2, 5},
            {1, 3, -2},
            {2, 4, -3},
            {3, 4, 9},
            {4, 0, 7}
        };

        bellmanFord(edges, 0, V);
    }
}
