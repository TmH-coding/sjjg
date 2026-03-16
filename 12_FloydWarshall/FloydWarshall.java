/*
 * ============================================================
 *  12. 弗洛伊德算法（Floyd-Warshall Algorithm）- Java 实现
 * ============================================================
 */

public class FloydWarshall {

    static final int INF = 99999;

    /**
     * Floyd-Warshall 算法
     *
     * @param graph 邻接矩阵
     * @return dist 最短距离矩阵
     */
    public static int[][] floydWarshall(int[][] graph) {
        int V = graph.length;
        int[][] dist = new int[V][V];

        // 初始化
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                dist[i][j] = graph[i][j];
            }
        }

        // 核心三重循环: k 是中间节点
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    if (dist[i][k] != INF && dist[k][j] != INF &&
                        dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        // 检测负权环
        for (int i = 0; i < V; i++) {
            if (dist[i][i] < 0) {
                System.out.println("警告: 检测到负权环!");
                break;
            }
        }

        return dist;
    }

    static void printMatrix(int[][] matrix, String name) {
        System.out.println(name + ":");
        for (int[] row : matrix) {
            for (int val : row) {
                if (val == INF) System.out.printf("%6s", "INF");
                else System.out.printf("%6d", val);
            }
            System.out.println();
        }
        System.out.println();
    }

    public static void main(String[] args) {
        int[][] graph = {
            {0,   8,   3,   INF},
            {INF, 0,   INF, 4  },
            {INF, INF, 0,   1  },
            {INF, 7,   -2,  0  }
        };

        printMatrix(graph, "原始邻接矩阵");

        int[][] dist = floydWarshall(graph);

        printMatrix(dist, "最短距离矩阵");

        // 打印部分路径
        System.out.println("各点对最短距离:");
        int V = graph.length;
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (i != j) {
                    String d = (dist[i][j] == INF) ? "INF" : String.valueOf(dist[i][j]);
                    System.out.printf("  %d -> %d : %s%n", i, j, d);
                }
            }
        }
    }
}
