/*
 * ============================================================
 *  11. 图遍历（Graph Traversals）- Java 实现
 *      - 广度优先搜索（BFS）
 *      - 深度优先搜索（DFS）—— 递归 & 迭代
 * ============================================================
 */

import java.util.*;

public class GraphTraversal {

    /** 邻接表表示的图 */
    private int vertices;
    private List<List<Integer>> adjList;

    public GraphTraversal(int vertices) {
        this.vertices = vertices;
        adjList = new ArrayList<>();
        for (int i = 0; i < vertices; i++) {
            adjList.add(new ArrayList<>());
        }
    }

    /** 添加无向边 */
    public void addEdge(int src, int dest) {
        adjList.get(src).add(dest);
        adjList.get(dest).add(src);
    }

    /**
     * BFS 广度优先搜索
     * 使用队列，逐层遍历
     */
    public void bfs(int start) {
        boolean[] visited = new boolean[vertices];
        Queue<Integer> queue = new LinkedList<>();

        visited[start] = true;
        queue.offer(start);

        System.out.printf("BFS 遍历顺序 (从节点 %d 开始): ", start);

        while (!queue.isEmpty()) {
            int current = queue.poll();
            System.out.print(current + " ");

            for (int neighbor : adjList.get(current)) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    queue.offer(neighbor);
                }
            }
        }
        System.out.println();
    }

    /**
     * DFS 深度优先搜索 —— 递归实现
     */
    public void dfs(int start) {
        boolean[] visited = new boolean[vertices];
        System.out.printf("DFS 遍历顺序-递归 (从节点 %d 开始): ", start);
        dfsHelper(start, visited);
        System.out.println();
    }

    private void dfsHelper(int vertex, boolean[] visited) {
        visited[vertex] = true;
        System.out.print(vertex + " ");

        for (int neighbor : adjList.get(vertex)) {
            if (!visited[neighbor]) {
                dfsHelper(neighbor, visited);
            }
        }
    }

    /**
     * DFS 深度优先搜索 —— 迭代实现（使用显式栈）
     */
    public void dfsIterative(int start) {
        boolean[] visited = new boolean[vertices];
        Deque<Integer> stack = new ArrayDeque<>();

        stack.push(start);

        System.out.printf("DFS 遍历顺序-迭代 (从节点 %d 开始): ", start);

        while (!stack.isEmpty()) {
            int current = stack.pop();
            if (visited[current]) continue;

            visited[current] = true;
            System.out.print(current + " ");

            // 逆序入栈以保证按顺序访问
            List<Integer> neighbors = adjList.get(current);
            for (int i = neighbors.size() - 1; i >= 0; i--) {
                if (!visited[neighbors.get(i)]) {
                    stack.push(neighbors.get(i));
                }
            }
        }
        System.out.println();
    }

    /** 打印邻接表 */
    public void printGraph() {
        System.out.println("图的结构 (邻接表):");
        for (int i = 0; i < vertices; i++) {
            System.out.printf("  %d -> %s%n", i, adjList.get(i));
        }
    }

    public static void main(String[] args) {
        /*
         * 构建如下无向图:
         *     0 --- 1 --- 2
         *     |   / |     |
         *     |  /  |     |
         *     3 --- 4     5
         *           |
         *           6
         */
        GraphTraversal g = new GraphTraversal(7);
        g.addEdge(0, 1);
        g.addEdge(0, 3);
        g.addEdge(1, 2);
        g.addEdge(1, 3);
        g.addEdge(1, 4);
        g.addEdge(2, 5);
        g.addEdge(3, 4);
        g.addEdge(4, 6);

        g.printGraph();
        System.out.println();
        g.bfs(0);
        System.out.println();
        g.dfs(0);
        System.out.println();
        g.dfsIterative(0);
    }
}
