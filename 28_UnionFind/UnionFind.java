/*
 * 28. 并查集（Union-Find）- Java 实现
 */
import java.util.*;

public class UnionFind {

    private int[] parent, rank, size;
    private int numSets;

    public UnionFind(int n) {
        parent = new int[n]; rank = new int[n]; size = new int[n];
        numSets = n;
        for (int i = 0; i < n; i++) { parent[i] = i; size[i] = 1; }
    }

    public int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    public boolean union(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return false;
        if (rank[rx] < rank[ry]) { parent[rx] = ry; size[ry] += size[rx]; }
        else if (rank[rx] > rank[ry]) { parent[ry] = rx; size[rx] += size[ry]; }
        else { parent[ry] = rx; size[rx] += size[ry]; rank[rx]++; }
        numSets--;
        return true;
    }

    public boolean connected(int x, int y) { return find(x) == find(y); }
    public int getSize(int x) { return size[find(x)]; }
    public int getNumSets() { return numSets; }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  并查集 (Java)");
        System.out.println("============================================\n");

        // 案例1: 朋友圈
        System.out.println("【朋友圈】");
        UnionFind uf = new UnionFind(6);
        int[][] friends = {{0,1},{1,2},{3,4}};
        for (int[] f : friends) { uf.union(f[0], f[1]); System.out.printf("  连接 %d-%d%n", f[0], f[1]); }
        System.out.println("  朋友圈数: " + uf.getNumSets());
        System.out.println("  0和2同圈: " + uf.connected(0, 2));
        System.out.println("  0和3同圈: " + uf.connected(0, 3));

        // 案例2: 岛屿数量
        System.out.println("\n【岛屿数量】");
        int[][] grid = {{1,1,0,0,0},{1,1,0,0,1},{0,0,0,1,1},{0,0,0,0,0}};
        int R = grid.length, C = grid[0].length;
        UnionFind uf2 = new UnionFind(R * C);
        int land = 0;
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) if (grid[i][j]==1) land++;
        int[][] dirs = {{0,1},{1,0}};
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++) if (grid[i][j]==1)
                for (int[] d : dirs) { int ni=i+d[0], nj=j+d[1];
                    if (ni<R && nj<C && grid[ni][nj]==1) uf2.union(i*C+j, ni*C+nj); }
        Set<Integer> roots = new HashSet<>();
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++)
            if (grid[i][j]==1) roots.add(uf2.find(i*C+j));
        System.out.println("  岛屿数量: " + roots.size());

        // 案例3: 环检测
        System.out.println("\n【环检测】");
        UnionFind uf3 = new UnionFind(4);
        int[][] edges = {{0,1},{1,2},{2,3},{3,0}};
        for (int[] e : edges) {
            if (uf3.connected(e[0], e[1])) System.out.printf("  边(%d,%d): 检测到环!%n", e[0], e[1]);
            else { uf3.union(e[0], e[1]); System.out.printf("  边(%d,%d): 无环%n", e[0], e[1]); }
        }
    }
}
