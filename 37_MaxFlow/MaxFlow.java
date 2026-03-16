/*
 * 37. 最大流 Edmonds-Karp - Java 实现
 */
import java.util.*;

public class MaxFlow {

    private int[][] capacity;
    private int n;

    public MaxFlow(int n) {
        this.n = n;
        capacity = new int[n][n];
    }

    public void addEdge(int u, int v, int cap) {
        capacity[u][v] += cap;
    }

    /** BFS 找增广路, 返回瓶颈容量 */
    private int bfs(int s, int t, int[] parent) {
        Arrays.fill(parent, -1);
        parent[s] = s;
        Queue<int[]> queue = new LinkedList<>();
        queue.offer(new int[]{s, Integer.MAX_VALUE});

        while (!queue.isEmpty()) {
            int[] curr = queue.poll();
            int u = curr[0], flow = curr[1];
            for (int v = 0; v < n; v++) {
                if (parent[v] == -1 && capacity[u][v] > 0) {
                    parent[v] = u;
                    int newFlow = Math.min(flow, capacity[u][v]);
                    if (v == t) return newFlow;
                    queue.offer(new int[]{v, newFlow});
                }
            }
        }
        return 0;
    }

    /** Edmonds-Karp 求最大流 */
    public int maxFlow(int s, int t) {
        int flow = 0;
        int[] parent = new int[n];
        int augment;

        while ((augment = bfs(s, t, parent)) > 0) {
            flow += augment;
            int curr = t;
            System.out.printf("  增广: 流量 %d, 路径: ", augment);
            List<Integer> path = new ArrayList<>();
            while (curr != s) {
                path.add(curr);
                int prev = parent[curr];
                capacity[prev][curr] -= augment;
                capacity[curr][prev] += augment;
                curr = prev;
            }
            path.add(s);
            Collections.reverse(path);
            System.out.println(path);
        }
        return flow;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  最大流 Edmonds-Karp (Java)");
        System.out.println("============================================\n");

        MaxFlow mf = new MaxFlow(6);
        mf.addEdge(0,1,16); mf.addEdge(0,2,13);
        mf.addEdge(1,2,10); mf.addEdge(1,3,9);
        mf.addEdge(2,1,4);  mf.addEdge(2,4,14);
        mf.addEdge(3,5,20); mf.addEdge(4,3,7);
        mf.addEdge(4,5,4);

        System.out.println("源点: 0, 汇点: 5\n");
        int result = mf.maxFlow(0, 5);
        System.out.println("\n最大流: " + result);
    }
}
