/*
 * ============================================================
 *  24. 二叉搜索树（BST）- Java 实现
 * ============================================================
 */

import java.util.*;

public class BST {

    static class Node {
        int key;
        Node left, right;
        Node(int key) { this.key = key; }
    }

    private Node root;

    /** 插入 */
    public void insert(int key) { root = insert(root, key); }

    private Node insert(Node node, int key) {
        if (node == null) return new Node(key);
        if (key < node.key) node.left = insert(node.left, key);
        else if (key > node.key) node.right = insert(node.right, key);
        return node;
    }

    /** 搜索 */
    public boolean search(int key) { return search(root, key) != null; }

    private Node search(Node node, int key) {
        if (node == null || node.key == key) return node;
        return key < node.key ? search(node.left, key) : search(node.right, key);
    }

    /** 删除 */
    public void delete(int key) { root = delete(root, key); }

    private Node delete(Node node, int key) {
        if (node == null) return null;
        if (key < node.key) { node.left = delete(node.left, key); return node; }
        if (key > node.key) { node.right = delete(node.right, key); return node; }

        // 找到节点
        if (node.left == null) return node.right;
        if (node.right == null) return node.left;

        // 两个子节点: 用中序后继替代
        Node successor = node.right;
        while (successor.left != null) successor = successor.left;
        node.key = successor.key;
        node.right = delete(node.right, successor.key);
        return node;
    }

    /** 中序遍历 (升序) */
    public List<Integer> inorder() {
        List<Integer> list = new ArrayList<>();
        inorder(root, list);
        return list;
    }

    private void inorder(Node node, List<Integer> list) {
        if (node == null) return;
        inorder(node.left, list);
        list.add(node.key);
        inorder(node.right, list);
    }

    /** 层序遍历 */
    public List<List<Integer>> levelOrder() {
        List<List<Integer>> result = new ArrayList<>();
        if (root == null) return result;
        Queue<Node> queue = new LinkedList<>();
        queue.offer(root);
        while (!queue.isEmpty()) {
            int size = queue.size();
            List<Integer> level = new ArrayList<>();
            for (int i = 0; i < size; i++) {
                Node node = queue.poll();
                level.add(node.key);
                if (node.left != null) queue.offer(node.left);
                if (node.right != null) queue.offer(node.right);
            }
            result.add(level);
        }
        return result;
    }

    /** 可视化 */
    public void print() { print(root, "", false); }

    private void print(Node node, String prefix, boolean isRight) {
        if (node == null) return;
        print(node.right, prefix + (isRight ? "      " : " |    "), true);
        System.out.println(prefix + (isRight ? " /" : " \\") + "---- " + node.key);
        print(node.left, prefix + (isRight ? " |    " : "      "), false);
    }

    public static void main(String[] args) {
        System.out.println("============================================");
        System.out.println("  二叉搜索树 (Java)");
        System.out.println("============================================\n");

        BST bst = new BST();
        int[] keys = {50, 30, 70, 20, 40, 60, 80, 35, 45};

        System.out.print("插入: ");
        for (int k : keys) { System.out.print(k + " "); bst.insert(k); }

        System.out.println("\n\nBST 结构:");
        bst.print();

        System.out.println("\n中序遍历 (升序): " + bst.inorder());
        System.out.println("层序遍历: " + bst.levelOrder());

        System.out.println("\n搜索 40: " + bst.search(40));
        System.out.println("搜索 25: " + bst.search(25));

        System.out.println("\n删除 30 后:");
        bst.delete(30);
        bst.print();
        System.out.println("\n中序遍历: " + bst.inorder());
    }
}
