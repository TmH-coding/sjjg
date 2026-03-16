/*
 * ============================================================
 *  6. 贪心算法（Greedy Algorithm）- Java 实现
 *     案例1: 活动选择  案例2: 分数背包  案例3: 零钱找零
 * ============================================================
 */

import java.util.*;

public class Greedy {

    /* ==================== 案例 1: 活动选择 ==================== */

    /**
     * 活动选择: 按结束时间排序，贪心选择结束最早的活动
     */
    public static List<int[]> activitySelection(int[][] activities) {
        // activities[i] = {start, end, id}
        Arrays.sort(activities, (a, b) -> a[1] - b[1]); // 按结束时间排序

        System.out.println("  按结束时间排序:");
        for (int[] act : activities) {
            System.out.printf("    活动%d: [%d, %d)%n", act[2], act[0], act[1]);
        }

        List<int[]> selected = new ArrayList<>();
        selected.add(activities[0]);
        int lastEnd = activities[0][1];

        System.out.println("\n  贪心选择:");
        System.out.printf("    选择活动%d [%d, %d)%n",
                activities[0][2], activities[0][0], activities[0][1]);

        for (int i = 1; i < activities.length; i++) {
            if (activities[i][0] >= lastEnd) {
                selected.add(activities[i]);
                System.out.printf("    选择活动%d [%d, %d)%n",
                        activities[i][2], activities[i][0], activities[i][1]);
                lastEnd = activities[i][1];
            }
        }

        System.out.println("  最多可选 " + selected.size() + " 个活动");
        return selected;
    }

    /* ==================== 案例 2: 分数背包 ==================== */

    /**
     * 分数背包: 按性价比降序排序，优先装性价比高的
     */
    public static double fractionalKnapsack(int[][] items, int capacity) {
        // items[i] = {weight, value, id}
        // 按性价比降序排序
        Arrays.sort(items, (a, b) -> {
            double ratioA = (double) a[1] / a[0];
            double ratioB = (double) b[1] / b[0];
            return Double.compare(ratioB, ratioA);
        });

        System.out.println("  按性价比排序:");
        for (int[] item : items) {
            System.out.printf("    物品%d: 重量=%d, 价值=%d, 性价比=%.2f%n",
                    item[2], item[0], item[1], (double) item[1] / item[0]);
        }

        double totalValue = 0;
        int remaining = capacity;

        System.out.printf("%n  装包过程 (容量 %d):%n", capacity);

        for (int[] item : items) {
            if (remaining <= 0) break;

            if (item[0] <= remaining) {
                totalValue += item[1];
                remaining -= item[0];
                System.out.printf("    装入物品%d 全部 (重量 %d, 价值 %d)%n",
                        item[2], item[0], item[1]);
            } else {
                double fraction = (double) remaining / item[0];
                totalValue += item[1] * fraction;
                System.out.printf("    装入物品%d 的 %.1f%% (重量 %d, 价值 %.1f)%n",
                        item[2], fraction * 100, remaining, item[1] * fraction);
                remaining = 0;
            }
        }

        return totalValue;
    }

    /* ==================== 案例 3: 零钱找零 ==================== */

    public static void coinChange(int[] coins, int amount) {
        System.out.printf("  找零 %d，硬币: %s%n", amount, Arrays.toString(coins));

        int remaining = amount;
        int totalCoins = 0;

        for (int coin : coins) {
            int count = remaining / coin;
            if (count > 0) {
                System.out.printf("    使用 %d 枚面值 %d 的硬币%n", count, coin);
                remaining -= count * coin;
                totalCoins += count;
            }
        }

        if (remaining == 0) {
            System.out.println("  共使用 " + totalCoins + " 枚硬币");
        } else {
            System.out.println("  无法凑出!");
        }
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("      贪心算法 (Java)");
        System.out.println("============================================\n");

        // 案例 1: 活动选择
        System.out.println("【案例 1: 活动选择问题】");
        int[][] activities = {
            {1, 4, 1}, {3, 5, 2}, {0, 6, 3}, {5, 7, 4},
            {3, 9, 5}, {5, 9, 6}, {6, 10, 7}, {8, 11, 8},
            {8, 12, 9}, {2, 14, 10}, {12, 16, 11}
        };
        activitySelection(activities);

        // 案例 2: 分数背包
        System.out.println("\n【案例 2: 分数背包问题】");
        int[][] items = {{10, 60, 1}, {20, 100, 2}, {30, 120, 3}};
        double maxVal = fractionalKnapsack(items, 50);
        System.out.printf("  背包最大价值: %.1f%n", maxVal);

        // 案例 3: 零钱找零
        System.out.println("\n【案例 3: 零钱找零 (贪心)】");
        int[] coins = {100, 50, 25, 10, 5, 1};
        coinChange(coins, 289);
    }
}
