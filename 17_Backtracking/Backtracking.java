/*
 * ============================================================
 *  17. 回溯算法（Backtracking）- Java 实现
 *      N皇后 / 全排列 / 子集生成
 * ============================================================
 */

import java.util.*;

public class Backtracking {

    /* ==================== 案例 1: N 皇后 ==================== */

    static int nQueensSolutions;

    public static List<List<String>> solveNQueens(int n) {
        List<List<String>> results = new ArrayList<>();
        int[] queens = new int[n]; // queens[row] = col
        boolean[] colUsed = new boolean[n];
        boolean[] diag1 = new boolean[2 * n];
        boolean[] diag2 = new boolean[2 * n];

        nQueensSolutions = 0;
        backtrackQueens(results, queens, 0, n, colUsed, diag1, diag2);
        return results;
    }

    private static void backtrackQueens(List<List<String>> results, int[] queens,
                                         int row, int n, boolean[] col,
                                         boolean[] diag1, boolean[] diag2) {
        if (row == n) {
            nQueensSolutions++;
            List<String> board = new ArrayList<>();
            for (int i = 0; i < n; i++) {
                char[] line = new char[n];
                Arrays.fill(line, '.');
                line[queens[i]] = 'Q';
                board.add(new String(line));
            }
            results.add(board);
            return;
        }

        for (int c = 0; c < n; c++) {
            int d1 = row - c + n - 1, d2 = row + c;
            if (col[c] || diag1[d1] || diag2[d2]) continue;

            queens[row] = c;
            col[c] = diag1[d1] = diag2[d2] = true;
            backtrackQueens(results, queens, row + 1, n, col, diag1, diag2);
            col[c] = diag1[d1] = diag2[d2] = false;
        }
    }

    /* ==================== 案例 2: 全排列 ==================== */

    public static List<List<Integer>> permute(int[] nums) {
        List<List<Integer>> results = new ArrayList<>();
        boolean[] used = new boolean[nums.length];
        backtrackPermute(results, new ArrayList<>(), nums, used);
        return results;
    }

    private static void backtrackPermute(List<List<Integer>> results,
                                          List<Integer> path, int[] nums, boolean[] used) {
        if (path.size() == nums.length) {
            results.add(new ArrayList<>(path));
            return;
        }
        for (int i = 0; i < nums.length; i++) {
            if (used[i]) continue;
            path.add(nums[i]);
            used[i] = true;
            backtrackPermute(results, path, nums, used);
            used[i] = false;
            path.remove(path.size() - 1);
        }
    }

    /* ==================== 案例 3: 子集生成 ==================== */

    public static List<List<Integer>> subsets(int[] nums) {
        List<List<Integer>> results = new ArrayList<>();
        backtrackSubsets(results, new ArrayList<>(), nums, 0);
        return results;
    }

    private static void backtrackSubsets(List<List<Integer>> results,
                                          List<Integer> path, int[] nums, int start) {
        results.add(new ArrayList<>(path));
        for (int i = start; i < nums.length; i++) {
            path.add(nums[i]);
            backtrackSubsets(results, path, nums, i + 1);
            path.remove(path.size() - 1);
        }
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("    回溯算法 (Java)");
        System.out.println("============================================\n");

        // 案例 1: N 皇后
        System.out.println("【N 皇后 (N=4)】");
        List<List<String>> queens = solveNQueens(4);
        for (int i = 0; i < queens.size(); i++) {
            System.out.println("  解 " + (i + 1) + ":");
            for (String row : queens.get(i))
                System.out.println("    " + row);
            System.out.println();
        }
        System.out.println("  4 皇后共 " + queens.size() + " 个解\n");

        // 案例 2: 全排列
        System.out.println("【全排列 [1,2,3]】");
        List<List<Integer>> perms = permute(new int[]{1, 2, 3});
        for (List<Integer> p : perms) System.out.println("  " + p);
        System.out.println("  共 " + perms.size() + " 种\n");

        // 案例 3: 子集
        System.out.println("【子集 [1,2,3]】");
        List<List<Integer>> subs = subsets(new int[]{1, 2, 3});
        for (List<Integer> s : subs) System.out.println("  " + s);
        System.out.println("  共 " + subs.size() + " 个子集");
    }
}
