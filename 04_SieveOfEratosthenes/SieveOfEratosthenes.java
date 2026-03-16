/*
 * ============================================================
 *  4. 埃拉托斯特尼筛法（Sieve of Eratosthenes）- Java 实现
 * ============================================================
 */

import java.util.ArrayList;
import java.util.List;

public class SieveOfEratosthenes {

    /**
     * 埃氏筛法: 找出 [2, n] 范围内所有素数
     *
     * @param n 上界
     * @return 素数列表
     */
    public static List<Integer> sieve(int n) {
        boolean[] isPrime = new boolean[n + 1];

        // 初始化: 全部假设为素数
        for (int i = 2; i <= n; i++) {
            isPrime[i] = true;
        }

        // 核心筛法: 从 i*i 开始标记 i 的倍数
        for (int i = 2; (long) i * i <= n; i++) {
            if (isPrime[i]) {
                for (int j = i * i; j <= n; j += i) {
                    isPrime[j] = false;
                }
            }
        }

        // 收集素数
        List<Integer> primes = new ArrayList<>();
        for (int i = 2; i <= n; i++) {
            if (isPrime[i]) primes.add(i);
        }
        return primes;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  埃拉托斯特尼筛法 (Java)");
        System.out.println("============================================\n");

        int n = 100;
        List<Integer> primes = sieve(n);

        System.out.printf("[2, %d] 范围内共有 %d 个素数:%n%n", n, primes.size());

        // 每行打印 10 个
        for (int i = 0; i < primes.size(); i++) {
            System.out.printf("%4d", primes.get(i));
            if ((i + 1) % 10 == 0) System.out.println();
        }
        if (primes.size() % 10 != 0) System.out.println();

        // 演示筛法过程
        System.out.println("\n筛法过程 (n=30):");
        boolean[] demo = new boolean[31];
        for (int i = 2; i <= 30; i++) demo[i] = true;

        System.out.print("初始: ");
        for (int i = 2; i <= 30; i++) System.out.printf("%3d", i);
        System.out.println();

        for (int i = 2; i * i <= 30; i++) {
            if (demo[i]) {
                for (int j = i * i; j <= 30; j += i) demo[j] = false;
                System.out.printf("筛%2d: ", i);
                for (int k = 2; k <= 30; k++) {
                    System.out.printf("%3s", demo[k] ? String.valueOf(k) : ".");
                }
                System.out.println();
            }
        }

        System.out.print("\n素数: ");
        for (int i = 2; i <= 30; i++) {
            if (demo[i]) System.out.print(i + " ");
        }
        System.out.println();
    }
}
