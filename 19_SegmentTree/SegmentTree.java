/*
 * ============================================================
 *  19. 线段树（Segment Tree）- Java 实现
 *      支持区间求和、单点修改、区间查询
 * ============================================================
 */

public class SegmentTree {

    private int[] tree;
    private int[] data;
    private int n;

    public SegmentTree(int[] arr) {
        n = arr.length;
        data = arr.clone();
        tree = new int[4 * n];
        build(1, 0, n - 1);
    }

    /** 建树: O(n) */
    private void build(int node, int start, int end) {
        if (start == end) {
            tree[node] = data[start];
            return;
        }
        int mid = (start + end) / 2;
        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    /** 单点修改: arr[idx] = val, O(log n) */
    public void update(int idx, int val) {
        data[idx] = val;
        update(1, 0, n - 1, idx, val);
    }

    private void update(int node, int start, int end, int idx, int val) {
        if (start == end) {
            tree[node] = val;
            return;
        }
        int mid = (start + end) / 2;
        if (idx <= mid) update(2 * node, start, mid, idx, val);
        else update(2 * node + 1, mid + 1, end, idx, val);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    /** 区间查询: sum[l, r], O(log n) */
    public int query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }

    private int query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return 0;          // 无交集
        if (l <= start && end <= r) return tree[node]; // 完全包含
        int mid = (start + end) / 2;
        return query(2 * node, start, mid, l, r)
             + query(2 * node + 1, mid + 1, end, l, r);
    }

    /** 打印树结构 */
    private void printTree(int node, int start, int end, int depth) {
        for (int i = 0; i < depth; i++) System.out.print("  ");
        System.out.printf("node%d [%d,%d] = %d%n", node, start, end, tree[node]);
        if (start == end) return;
        int mid = (start + end) / 2;
        printTree(2 * node, start, mid, depth + 1);
        printTree(2 * node + 1, mid + 1, end, depth + 1);
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  线段树 (Java)");
        System.out.println("============================================\n");

        int[] arr = {1, 3, 5, 7, 9, 11};
        SegmentTree st = new SegmentTree(arr);

        System.out.print("原始数组: ");
        for (int v : arr) System.out.print(v + " ");
        System.out.println("\n");

        System.out.println("线段树结构:");
        st.printTree(1, 0, arr.length - 1, 0);

        System.out.println("\n区间查询:");
        System.out.println("  sum[0,5] = " + st.query(0, 5));
        System.out.println("  sum[1,3] = " + st.query(1, 3) + "  (3+5+7)");
        System.out.println("  sum[2,4] = " + st.query(2, 4) + "  (5+7+9)");

        System.out.println("\n单点修改: arr[2] = 5 -> 10");
        st.update(2, 10);
        System.out.println("  sum[1,3] = " + st.query(1, 3) + "  (3+10+7)");
        System.out.println("  sum[0,5] = " + st.query(0, 5) + "  (1+3+10+7+9+11)");
    }
}
