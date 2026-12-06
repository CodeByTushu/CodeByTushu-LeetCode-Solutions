/**
 * Problem: LeetCode 2097 - Valid Arrangement of Pairs
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.*;

class Solution {
    public int[][] validArrangement(int[][] pairs) {
        // Graph: node -> edges (adjacency list), values 10^9 tak ja sakti hain isliye HashMap
        Map<Integer, Deque<Integer>> graph = new HashMap<>();
        Map<Integer, Integer> outDeg = new HashMap<>();
        Map<Integer, Integer> inDeg = new HashMap<>();

        for (int[] p : pairs) {
            graph.computeIfAbsent(p[0], k -> new ArrayDeque<>()).add(p[1]);
            outDeg.merge(p[0], 1, Integer::sum);
            inDeg.merge(p[1], 1, Integer::sum);
        }

        // Start node: jiska out - in == 1. Agar aisa koi nahi, toh Euler circuit hai, koi bhi node chalega.
        int start = pairs[0][0];
        for (int node : outDeg.keySet()) {
            if (outDeg.get(node) - inDeg.getOrDefault(node, 0) == 1) {
                start = node;
                break;
            }
        }

        // Hierholzer's algorithm (iterative, recursion se stack overflow na ho)
        List<Integer> path = new ArrayList<>();
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(start);

        while (!stack.isEmpty()) {
            int u = stack.peek();
            Deque<Integer> edges = graph.get(u);

            if (edges != null && !edges.isEmpty()) {
                stack.push(edges.poll());
            } else {
                path.add(stack.pop());
            }
        }

        // path ulta bana hai (end se start), isliye reverse karo
        Collections.reverse(path);

        int[][] res = new int[pairs.length][2];
        for (int i = 0; i < pairs.length; i++) {
            res[i][0] = path.get(i);
            res[i][1] = path.get(i + 1);
        }
        return res;
    }
}
