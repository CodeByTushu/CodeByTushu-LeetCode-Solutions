/**
 * Problem: LeetCode 1203 - Sort Items by Groups Respecting Dependencies
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.*;

class Solution {
    public int[] sortItems(int n, int m, int[] group, List<List<Integer>> beforeItems) {
        // Jin items ka koi group nahi hai, unhe alag-alag naya group de do
        int groupId = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) group[i] = groupId++;
        }

        // Dono level ke graph: item graph aur group graph
        List<Integer>[] itemGraph = new List[n];
        List<Integer>[] groupGraph = new List[groupId];
        for (int i = 0; i < n; i++) itemGraph[i] = new ArrayList<>();
        for (int i = 0; i < groupId; i++) groupGraph[i] = new ArrayList<>();

        int[] itemIndeg = new int[n];
        int[] groupIndeg = new int[groupId];

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems.get(i)) {
                // prev -> i (prev pehle aana chahiye)
                itemGraph[prev].add(i);
                itemIndeg[i]++;

                // Agar alag groups hain toh group-level dependency bhi banti hai
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].add(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        List<Integer> itemOrder = topoSort(itemGraph, itemIndeg, n);
        List<Integer> groupOrder = topoSort(groupGraph, groupIndeg, groupId);

        // Cycle hai toh koi solution nahi
        if (itemOrder.isEmpty() || groupOrder.isEmpty()) return new int[0];

        // Items ko unke group ke hisaab se bucket karo (itemOrder ka relative order bana rahega)
        List<Integer>[] byGroup = new List[groupId];
        for (int i = 0; i < groupId; i++) byGroup[i] = new ArrayList<>();
        for (int item : itemOrder) byGroup[group[item]].add(item);

        // Group order ke hisaab se items ko jodo
        int[] res = new int[n];
        int idx = 0;
        for (int g : groupOrder) {
            for (int item : byGroup[g]) res[idx++] = item;
        }
        return res;
    }

    // Kahn's algorithm. Cycle ho toh empty list return karta hai.
    private List<Integer> topoSort(List<Integer>[] graph, int[] indeg, int size) {
        Queue<Integer> q = new ArrayDeque<>();
        for (int i = 0; i < size; i++) {
            if (indeg[i] == 0) q.offer(i);
        }

        List<Integer> order = new ArrayList<>();
        while (!q.isEmpty()) {
            int u = q.poll();
            order.add(u);
            for (int v : graph[u]) {
                if (--indeg[v] == 0) q.offer(v);
            }
        }

        return order.size() == size ? order : new ArrayList<>();
    }
}
