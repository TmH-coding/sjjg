/*
 * ============================================================
 *  15. 拓扑排序（Topological Sorting）- Java 实现
 * ============================================================
 */

import java.util.*;

public class TopologicalSort {

    private int vertices;
    private List<List<Integer>> adjList;

    public TopologicalSort(int vertices) {
        this.vertices = vertices;
        adjList = new ArrayList<>();
        for (int i = 0; i < vertices; i++) {
            adjList.add(new ArrayList<>());
        }
    }

    /** 添加有向边 u -> v */
    public void addEdge(int u, int v) {
        adjList.get(u).add(v);
    }

    /* ==================== 方法一: Kahn 算法 (BFS) ==================== */

    /**
     * Kahn 算法 (BFS 实现)
     * 基于入度，每次移除入度为 0 的节点
     *
     * @return 拓扑排序结果, 若有环返回 null
     */
    public List<Integer> topoSortKahn() {
        int[] inDegree = new int[vertices];

        // 计算入度
        for (int u = 0; u < vertices; u++) {
            for (int v : adjList.get(u)) {
                inDegree[v]++;
            }
        }

        // 所有入度为 0 的节点入队
        Queue<Integer> queue = new LinkedList<>();
        for (int i = 0; i < vertices; i++) {
            if (inDegree[i] == 0) {
                queue.offer(i);
            }
        }

        List<Integer> result = new ArrayList<>();

        while (!queue.isEmpty()) {
            int u = queue.poll();
            result.add(u);

            for (int v : adjList.get(u)) {
                inDegree[v]--;
                if (inDegree[v] == 0) {
                    queue.offer(v);
                }
            }
        }

        // 检测环
        if (result.size() != vertices) {
            System.out.println("警告: 图中存在环，无法完成拓扑排序!");
            return null;
        }
        return result;
    }

    /* ==================== 方法二: DFS 方法 ==================== */

    /**
     * DFS 实现拓扑排序
     * 后序遍历 + 逆序 = 拓扑排序
     *
     * @return 拓扑排序结果
     */
    public List<Integer> topoSortDFS() {
        boolean[] visited = new boolean[vertices];
        Deque<Integer> stack = new ArrayDeque<>();

        for (int i = 0; i < vertices; i++) {
            if (!visited[i]) {
                dfsHelper(i, visited, stack);
            }
        }

        // 弹栈得到拓扑排序
        List<Integer> result = new ArrayList<>();
        while (!stack.isEmpty()) {
            result.add(stack.pop());
        }
        return result;
    }

    private void dfsHelper(int u, boolean[] visited, Deque<Integer> stack) {
        visited[u] = true;

        for (int v : adjList.get(u)) {
            if (!visited[v]) {
                dfsHelper(v, visited, stack);
            }
        }

        // 后序: 所有邻居处理完后入栈
        stack.push(u);
    }

    /** 打印邻接表 */
    public void printGraph() {
        System.out.println("图的邻接表 (有向图):");
        for (int i = 0; i < vertices; i++) {
            System.out.printf("  %d -> %s%n", i, adjList.get(i));
        }
    }

    public static void main(String[] args) {
        /*
         * 有向无环图 (DAG) - 课程依赖关系示例:
         *
         *   5 --> 0 <-- 4
         *   |           |
         *   v           v
         *   2 --> 3 --> 1
         *
         * 可能的拓扑排序: 4 5 2 3 1 0, 5 4 2 3 1 0, ...
         */
        TopologicalSort g = new TopologicalSort(6);
        g.addEdge(5, 0);
        g.addEdge(5, 2);
        g.addEdge(4, 0);
        g.addEdge(4, 1);
        g.addEdge(2, 3);
        g.addEdge(3, 1);

        System.out.println("=== 拓扑排序 ===\n");
        g.printGraph();
        System.out.println();

        // 方法一: Kahn (BFS)
        List<Integer> result1 = g.topoSortKahn();
        if (result1 != null) {
            System.out.println("拓扑排序 (Kahn/BFS): " + result1);
        }

        // 方法二: DFS
        List<Integer> result2 = g.topoSortDFS();
        System.out.println("拓扑排序 (DFS):       " + result2);

        System.out.println("\n--- 测试含环图 ---");
        TopologicalSort g2 = new TopologicalSort(3);
        g2.addEdge(0, 1);
        g2.addEdge(1, 2);
        g2.addEdge(2, 0); // 形成环
        List<Integer> result3 = g2.topoSortKahn();
        if (result3 == null) {
            System.out.println("Kahn 算法正确检测到环!");
        }
    }
}
