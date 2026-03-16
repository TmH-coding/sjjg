/*
 * 36. Tarjan 强连通分量 - Java 实现
 */
import java.util.*;

public class Tarjan {

    private int n, timer, sccCount;
    private List<List<Integer>> adj;
    private int[] dfn, low, sccId;
    private boolean[] inStack;
    private Deque<Integer> stack;

    public Tarjan(int n) {
        this.n = n;
        adj = new ArrayList<>();
        for (int i = 0; i < n; i++) adj.add(new ArrayList<>());
        dfn = new int[n]; low = new int[n]; sccId = new int[n];
        inStack = new boolean[n];
        stack = new ArrayDeque<>();
    }

    public void addEdge(int u, int v) { adj.get(u).add(v); }

    public List<List<Integer>> findSCCs() {
        List<List<Integer>> sccs = new ArrayList<>();
        for (int i = 0; i < n; i++)
            if (dfn[i] == 0) dfs(i, sccs);
        return sccs;
    }

    private void dfs(int u, List<List<Integer>> sccs) {
        dfn[u] = low[u] = ++timer;
        stack.push(u);
        inStack[u] = true;

        for (int v : adj.get(u)) {
            if (dfn[v] == 0) { dfs(v, sccs); low[u] = Math.min(low[u], low[v]); }
            else if (inStack[v]) low[u] = Math.min(low[u], dfn[v]);
        }

        if (dfn[u] == low[u]) {
            sccCount++;
            List<Integer> scc = new ArrayList<>();
            int v;
            do {
                v = stack.pop(); inStack[v] = false;
                sccId[v] = sccCount; scc.add(v);
            } while (v != u);
            sccs.add(scc);
        }
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  Tarjan 强连通分量 (Java)");
        System.out.println("============================================\n");

        Tarjan t = new Tarjan(6);
        t.addEdge(0,1); t.addEdge(1,2); t.addEdge(2,0);
        t.addEdge(1,3); t.addEdge(3,4); t.addEdge(4,3);
        t.addEdge(2,5);

        System.out.println("边: 0->1, 1->2, 2->0, 1->3, 3->4, 4->3, 2->5\n");

        List<List<Integer>> sccs = t.findSCCs();
        System.out.println("强连通分量:");
        for (int i = 0; i < sccs.size(); i++)
            System.out.printf("  SCC %d: %s%n", i + 1, sccs.get(i));
        System.out.println("共 " + sccs.size() + " 个 SCC");
    }
}
