/*
 * 30. LRU 缓存 - Java 实现 (哈希表 + 双向链表)
 */
import java.util.*;

public class LRUCache {

    class DLNode {
        int key, value;
        DLNode prev, next;
        DLNode() {}
        DLNode(int k, int v) { key = k; value = v; }
    }

    private int capacity, size;
    private Map<Integer, DLNode> map;
    private DLNode head, tail; // 哨兵

    public LRUCache(int capacity) {
        this.capacity = capacity;
        map = new HashMap<>();
        head = new DLNode(); tail = new DLNode();
        head.next = tail; tail.prev = head;
    }

    public int get(int key) {
        DLNode node = map.get(key);
        if (node == null) return -1;
        moveToHead(node);
        return node.value;
    }

    public void put(int key, int value) {
        DLNode node = map.get(key);
        if (node != null) { node.value = value; moveToHead(node); return; }

        DLNode newNode = new DLNode(key, value);
        map.put(key, newNode);
        addToHead(newNode);
        size++;

        if (size > capacity) {
            DLNode lru = removeTail();
            map.remove(lru.key);
            size--;
        }
    }

    private void addToHead(DLNode node) {
        node.next = head.next; node.prev = head;
        head.next.prev = node; head.next = node;
    }

    private void removeNode(DLNode node) {
        node.prev.next = node.next; node.next.prev = node.prev;
    }

    private void moveToHead(DLNode node) { removeNode(node); addToHead(node); }

    private DLNode removeTail() {
        DLNode node = tail.prev; removeNode(node); return node;
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  LRU 缓存 (Java)");
        System.out.println("============================================\n");

        LRUCache cache = new LRUCache(3);

        cache.put(1, 100); System.out.println("put(1, 100)");
        cache.put(2, 200); System.out.println("put(2, 200)");
        cache.put(3, 300); System.out.println("put(3, 300)");
        System.out.println("缓存: [3:300, 2:200, 1:100]\n");

        System.out.println("get(1) = " + cache.get(1) + "  (1变为最近使用)");
        System.out.println("缓存: [1:100, 3:300, 2:200]\n");

        System.out.println("put(4, 400)  (淘汰LRU=2)");
        cache.put(4, 400);
        System.out.println("缓存: [4:400, 1:100, 3:300]\n");

        System.out.println("get(2) = " + cache.get(2) + "  (已淘汰)");
        System.out.println("get(3) = " + cache.get(3));
        System.out.println("get(4) = " + cache.get(4));
    }
}
