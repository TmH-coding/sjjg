/*
 * ============================================================
 *  26. A* 搜索算法 - Java 实现
 * ============================================================
 */

import java.util.*;

public class AStar {

    static final int[] DR = {-1, 1, 0, 0};
    static final int[] DC = {0, 0, -1, 1};

    static int manhattan(int r1, int c1, int r2, int c2) {
        return Math.abs(r1 - r2) + Math.abs(c1 - c2);
    }

    public static List<int[]> astar(int[][] grid, int sr, int sc, int er, int ec) {
        int rows = grid.length, cols = grid[0].length;
        int[][] gVal = new int[rows][cols];
        int[][] parentR = new int[rows][cols];
        int[][] parentC = new int[rows][cols];
        boolean[][] closed = new boolean[rows][cols];

        for (int[] row : gVal) Arrays.fill(row, Integer.MAX_VALUE);
        for (int[] row : parentR) Arrays.fill(row, -1);
        for (int[] row : parentC) Arrays.fill(row, -1);

        gVal[sr][sc] = 0;
        // {f, g, row, col}
        PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> a[0] - b[0]);
        pq.offer(new int[]{manhattan(sr, sc, er, ec), 0, sr, sc});

        int explored = 0;

        while (!pq.isEmpty()) {
            int[] curr = pq.poll();
            int r = curr[2], c = curr[3];

            if (closed[r][c]) continue;
            closed[r][c] = true;
            explored++;

            if (r == er && c == ec) {
                System.out.printf("  找到路径! 探索了 %d 个节点, 代价: %d%n", explored, gVal[r][c]);

                // 回溯路径
                List<int[]> path = new ArrayList<>();
                int pr = er, pc = ec;
                while (pr != -1 && pc != -1) {
                    path.add(new int[]{pr, pc});
                    int tr = parentR[pr][pc], tc = parentC[pr][pc];
                    pr = tr; pc = tc;
                }
                Collections.reverse(path);
                return path;
            }

            for (int d = 0; d < 4; d++) {
                int nr = r + DR[d], nc = c + DC[d];
                if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
                if (grid[nr][nc] == 1 || closed[nr][nc]) continue;

                int newG = gVal[r][c] + 1;
                if (newG < gVal[nr][nc]) {
                    gVal[nr][nc] = newG;
                    parentR[nr][nc] = r;
                    parentC[nr][nc] = c;
                    int f = newG + manhattan(nr, nc, er, ec);
                    pq.offer(new int[]{f, newG, nr, nc});
                }
            }
        }

        System.out.println("  未找到路径!");
        return Collections.emptyList();
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  A* 搜索算法 (Java)");
        System.out.println("============================================\n");

        int[][] grid = {
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 1, 0, 0, 0, 0},
            {0, 0, 0, 1, 0, 0, 0, 0},
            {0, 0, 0, 1, 0, 0, 1, 0},
            {0, 0, 0, 1, 0, 0, 1, 0},
            {0, 0, 0, 0, 0, 0, 1, 0},
            {0, 0, 0, 0, 1, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0}
        };

        int sr = 0, sc = 0, er = 7, ec = 7;
        System.out.printf("起点: (%d,%d), 终点: (%d,%d)%n%n", sr, sc, er, ec);

        List<int[]> path = astar(grid, sr, sc, er, ec);

        // 可视化
        Set<String> pathSet = new HashSet<>();
        for (int[] p : path) pathSet.add(p[0] + "," + p[1]);

        System.out.println("\n  路径地图:");
        for (int i = 0; i < grid.length; i++) {
            System.out.print("    ");
            for (int j = 0; j < grid[0].length; j++) {
                if (i == sr && j == sc) System.out.print("S ");
                else if (i == er && j == ec) System.out.print("E ");
                else if (pathSet.contains(i + "," + j)) System.out.print("* ");
                else if (grid[i][j] == 1) System.out.print("# ");
                else System.out.print(". ");
            }
            System.out.println();
        }
    }
}
