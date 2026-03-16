/*
 * 34. 矩阵快速幂 - Java 实现
 */
public class MatrixPow {

    static final long MOD = 1_000_000_007L;

    /** 矩阵乘法 */
    static long[][] multiply(long[][] A, long[][] B) {
        int n = A.length;
        long[][] C = new long[n][n];
        for (int i = 0; i < n; i++)
            for (int k = 0; k < n; k++)
                if (A[i][k] != 0)
                    for (int j = 0; j < n; j++)
                        C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
        return C;
    }

    /** 矩阵快速幂: M^exp */
    static long[][] matPow(long[][] M, long exp) {
        int n = M.length;
        long[][] result = new long[n][n]; // 单位矩阵
        for (int i = 0; i < n; i++) result[i][i] = 1;

        while (exp > 0) {
            if ((exp & 1) == 1) result = multiply(result, M);
            M = multiply(M, M);
            exp >>= 1;
        }
        return result;
    }

    /** 斐波那契 F(n) mod 10^9+7 */
    static long fibonacci(long n) {
        if (n <= 1) return n;
        long[][] M = {{1, 1}, {1, 0}};
        long[][] res = matPow(M, n - 1);
        return res[0][0];
    }

    /** 三阶递推 f(n) = 2f(n-1)+f(n-2)+3f(n-3) */
    static long tripleRec(long n) {
        if (n <= 1) return 1;
        if (n == 2) return 3;
        long[][] M = {{2,1,3},{1,0,0},{0,1,0}};
        long[][] res = matPow(M, n - 2);
        return (res[0][0] * 3 + res[0][1] + res[0][2]) % MOD;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  矩阵快速幂 (Java)");
        System.out.println("============================================\n");

        System.out.println("【斐波那契 (mod 10^9+7)】");
        long[] ns = {10, 50, 100, 1_000_000_000L};
        for (long n : ns) System.out.printf("  F(%d) = %d%n", n, fibonacci(n));

        System.out.println("\n【三阶递推 f(n)=2f(n-1)+f(n-2)+3f(n-3)】");
        for (int i = 0; i <= 8; i++) System.out.printf("  f(%d) = %d%n", i, tripleRec(i));

        System.out.println("\n  优势: 递推 O(n) -> 矩阵快速幂 O(k^3 * log n)");
        System.out.println("  当 n=10^18 时, 递推不可行, 矩阵快速幂仍然很快");
    }
}
