/*
 * ============================================================
 *  21. 哈希表（Hash Table）- Java 实现
 *      手写链地址法哈希表
 * ============================================================
 */

public class HashTable {

    private static final int TABLE_SIZE = 10;

    static class Entry {
        String key;
        int value;
        Entry next;

        Entry(String key, int value) {
            this.key = key;
            this.value = value;
        }
    }

    private Entry[] buckets = new Entry[TABLE_SIZE];
    private int size = 0;

    /** 哈希函数 */
    private int hash(String key) {
        int h = 0;
        for (char c : key.toCharArray()) {
            h = h * 31 + c;
        }
        return Math.abs(h % TABLE_SIZE);
    }

    /** 插入/更新 */
    public void put(String key, int value) {
        int idx = hash(key);
        Entry curr = buckets[idx];
        while (curr != null) {
            if (curr.key.equals(key)) { curr.value = value; return; }
            curr = curr.next;
        }
        Entry entry = new Entry(key, value);
        entry.next = buckets[idx];
        buckets[idx] = entry;
        size++;
    }

    /** 查找, 返回 null 表示不存在 */
    public Integer get(String key) {
        int idx = hash(key);
        Entry curr = buckets[idx];
        while (curr != null) {
            if (curr.key.equals(key)) return curr.value;
            curr = curr.next;
        }
        return null;
    }

    /** 删除 */
    public boolean remove(String key) {
        int idx = hash(key);
        Entry curr = buckets[idx], prev = null;
        while (curr != null) {
            if (curr.key.equals(key)) {
                if (prev != null) prev.next = curr.next;
                else buckets[idx] = curr.next;
                size--;
                return true;
            }
            prev = curr;
            curr = curr.next;
        }
        return false;
    }

    /** 打印 */
    public void print() {
        System.out.printf("  哈希表 (大小=%d, 负载因子=%.2f):%n", size, (float) size / TABLE_SIZE);
        for (int i = 0; i < TABLE_SIZE; i++) {
            System.out.printf("    [%d]: ", i);
            Entry curr = buckets[i];
            if (curr == null) System.out.print("(空)");
            while (curr != null) {
                System.out.printf("(\"%s\":%d)", curr.key, curr.value);
                if (curr.next != null) System.out.print(" -> ");
                curr = curr.next;
            }
            System.out.println();
        }
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  哈希表 (Java 手写实现)");
        System.out.println("============================================\n");

        HashTable map = new HashTable();

        System.out.println("插入:");
        String[] keys = {"apple", "banana", "cherry", "date", "elderberry", "fig"};
        int[] vals = {5, 3, 8, 2, 7, 4};
        for (int i = 0; i < keys.length; i++) {
            map.put(keys[i], vals[i]);
            System.out.printf("  put(\"%s\", %d)  hash=%d%n", keys[i], vals[i], map.hash(keys[i]));
        }

        System.out.println();
        map.print();

        System.out.println("\n查找:");
        System.out.println("  get(\"apple\")  = " + map.get("apple"));
        System.out.println("  get(\"cherry\") = " + map.get("cherry"));
        System.out.println("  get(\"grape\")  = " + map.get("grape"));

        System.out.println("\n更新 apple -> 10:");
        map.put("apple", 10);
        System.out.println("  get(\"apple\")  = " + map.get("apple"));

        System.out.println("\n删除 banana:");
        map.remove("banana");
        map.print();
    }
}
