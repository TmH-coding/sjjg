/*
 * 32. 前缀和与差分数组 - Java 实现
 */
import java.util.*;

public class PrefixSum {

    /** 一维前缀和 */
    static void demo1D() {
        System.out.println("【一维前缀和】");
        int[] arr = {2, 4, 1, 5, 3, 7, 2};
        int[] prefix = new int[arr.length + 1];
        for (int i = 0; i < arr.length; i++) prefix[i + 1] = prefix[i] + arr[i];

        System.out.println("  arr:    " + Arrays.toString(arr));
        System.out.println("  prefix: " + Arrays.toString(prefix));
        int l = 2, r = 5;
        System.out.printf("  sum[%d..%d] = %d - %d = %d%n%n", l, r, prefix[r+1], prefix[l], prefix[r+1]-prefix[l]);
    }

    /** 二维前缀和 */
    static void demo2D() {
        System.out.println("【二维前缀和】");
        int[][] mat = {{1,2,3,4},{5,6,7,8},{9,10,11,12}};
        int R = mat.length, C = mat[0].length;
        int[][] pre = new int[R + 1][C + 1];
        for (int i = 1; i <= R; i++)
            for (int j = 1; j <= C; j++)
                pre[i][j] = mat[i-1][j-1] + pre[i-1][j] + pre[i][j-1] - pre[i-1][j-1];

        int r1=1,c1=1,r2=2,c2=3;
        int sum = pre[r2+1][c2+1] - pre[r1][c2+1] - pre[r2+1][c1] + pre[r1][c1];
        System.out.printf("  子矩阵(%d,%d)->(%d,%d) = %d (6+7+8+10+11+12=54)%n%n", r1,c1,r2,c2,sum);
    }

    /** 差分数组 */
    static void demoDiff() {
        System.out.println("【差分数组 - 区间加法】");
        int n = 8;
        int[] diff = new int[n + 1];

        int[][] ops = {{1,4,3}, {2,6,5}, {0,3,-2}};
        for (int[] op : ops) {
            int l = op[0], r = op[1], val = op[2];
            diff[l] += val;
            if (r + 1 <= n) diff[r + 1] -= val;
            System.out.printf("  [%d,%d] 加 %d%n", l, r, val);
        }

        int[] arr = new int[n];
        arr[0] = diff[0];
        for (int i = 1; i < n; i++) arr[i] = arr[i-1] + diff[i];
        System.out.println("  结果: " + Arrays.toString(arr));
        System.out.println("  验证: [-2, 1, 6, 6, 8, 5, 5, 0]");
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  前缀和 & 差分数组 (Java)");
        System.out.println("============================================\n");
        demo1D(); demo2D(); demoDiff();
    }
}
