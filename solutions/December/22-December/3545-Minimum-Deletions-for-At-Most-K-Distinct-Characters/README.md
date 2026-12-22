# 3545. Minimum Deletions for At Most K Distinct Characters

**Difficulty:** 🟢 Easy  
**LeetCode Link:** [https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/](https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/sfpBf9RTeSU)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given a string `s` consisting of lowercase English letters and an integer `k`.

Return the **minimum** number of deletions required so that `s` contains **at most** `k` distinct characters.

---

## 💡 Intuition & Approach

1. **Frequency Counting**:
   - Count how many times each lowercase letter `'a'` through `'z'` appears in `s` using a fixed 26-element array.

2. **Greedy Least-Frequent Removal**:
   - Collect all non-zero character frequencies into a list and sort them in ascending order.
   - Let `d` be the number of distinct characters (`list.size()`). If `d <= k`, `0` deletions are needed.
   - Otherwise, we must eliminate `d - k` distinct characters completely; greedily deleting the `d - k` characters with the smallest frequencies minimizes total deletions.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n)$ — Counting frequencies takes $\mathcal{O}(n)$, and sorting/summing at most 26 integers takes $\mathcal{O}(1)$.
- **Space Complexity:** $\mathcal{O}(1)$ — Fixed-size 26-element frequency array and list of at most 26 counts.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 3545 - Minimum Deletions for At Most K Distinct Characters
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

class Solution {
    public int minDeletion(String s, int k) {
        int[] freq = new int[26];
        for (char c : s.toCharArray()) {
            freq[c - 'a']++;
        }

        // sirf jo characters maujood hain unki frequency collect karo
        List<Integer> list = new ArrayList<>();
        for (int f : freq) {
            if (f > 0) list.add(f);
        }

        Collections.sort(list);

        int removeCount = list.size() - k;
        int deletions = 0;

        for (int i = 0; i < removeCount; i++) {
            deletions += list.get(i);
        }

        return deletions;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 3545 - Minimum Deletions for At Most K Distinct Characters
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def minDeletion(self, s: str, k: int) -> int:
        freq = [0] * 26
        for ch in s:
            freq[ord(ch) - ord('a')] += 1

        # collect frequencies of present characters only
        present = sorted(f for f in freq if f > 0)

        remove_count = len(present) - k
        if remove_count <= 0:
            return 0

        return sum(present[:remove_count])
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 3545 - Minimum Deletions for At Most K Distinct Characters
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    int minDeletion(string s, int k) {
        int freq[26] = {0};
        for (char c : s) {
            freq[c - 'a']++;
        }

        vector<int> present;
        for (int f : freq) {
            if (f > 0) present.push_back(f);
        }

        sort(present.begin(), present.end());

        int removeCount = static_cast<int>(present.size()) - k;
        int deletions = 0;
        for (int i = 0; i < removeCount; i++) {
            deletions += present[i];
        }

        return deletions;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 3545 - Minimum Deletions for At Most K Distinct Characters
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @param {number} k
 * @return {number}
 */
var minDeletion = function(s, k) {
    const freq = new Array(26).fill(0);
    for (let i = 0; i < s.length; i++) {
        freq[s.charCodeAt(i) - 97]++;
    }

    const present = [];
    for (const f of freq) {
        if (f > 0) present.push(f);
    }

    present.sort((a, b) => a - b);

    const removeCount = present.length - k;
    let deletions = 0;

    for (let i = 0; i < removeCount; i++) {
        deletions += present[i];
    }

    return deletions;
};
```
