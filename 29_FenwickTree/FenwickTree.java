/*
 * 29. 树状数组（Fenwick Tree）- Java 实现
 */
import java.util.*;

public class FenwickTree {
    private int[] tree;
    private int n;

    public FenwickTree(int n) { this.n = n; tree = new int[n + 1]; }

    private int lowbit(int x) { return x & (-x); }

    /** 单点修改: arr[i] += delta */
    public void update(int i, int delta) {
        for (; i <= n; i += lowbit(i)) tree[i] += delta;
    }

    /** 前缀查询: sum[1..i] */
    public int query(int i) {
        int sum = 0;
        for (; i > 0; i -= lowbit(i)) sum += tree[i];
        return sum;
    }

    /** 区间查询: sum[l..r] */
    public int rangeQuery(int l, int r) { return query(r) - query(l - 1); }

    /** 从数组建树 */
    public static FenwickTree build(int[] arr) {
        FenwickTree ft = new FenwickTree(arr.length - 1);
        for (int i = 1; i < arr.length; i++) ft.update(i, arr[i]);
        return ft;
    }

    /** 逆序对计数 */
    public static long countInversions(int[] arr) {
        int max = Arrays.stream(arr).max().getAsInt();
        FenwickTree ft = new FenwickTree(max);
        long inv = 0;
        for (int i = arr.length - 1; i >= 0; i--) {
            inv += ft.query(arr[i] - 1);
            ft.update(arr[i], 1);
        }
        return inv;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  树状数组 (Java)");
        System.out.println("============================================\n");

        int[] arr = {0, 3, 2, -1, 6, 5, 4, -3, 3, 7, 2}; // 1-indexed
        FenwickTree ft = build(arr);

        System.out.print("数组: "); for (int i=1; i<=10; i++) System.out.print(arr[i]+" "); System.out.println();
        System.out.println("query(5) = " + ft.query(5) + "  (3+2-1+6+5=15)");
        System.out.println("range[3,7] = " + ft.rangeQuery(3, 7) + "  (-1+6+5+4-3=11)");

        ft.update(4, 10);
        System.out.println("\narr[4]+=10 后:");
        System.out.println("query(5) = " + ft.query(5));
        System.out.println("range[3,7] = " + ft.rangeQuery(3, 7));

        System.out.println("\nlowbit:");
        for (int i = 1; i <= 8; i++)
            System.out.printf("  lowbit(%d)=%d, tree[%d]管辖[%d,%d]%n", i, i&(-i), i, i-(i&(-i))+1, i);

        System.out.println("\n逆序对:");
        int[] arr2 = {5, 3, 4, 2, 1};
        System.out.println("数组: " + Arrays.toString(arr2));
        System.out.println("逆序对数: " + countInversions(arr2));
    }
}
