# LeetCode 1201: Ugly Number III

- **Publication Date:** 01 December 2026
- **Difficulty:** Medium
- **Problem Link:** [https://leetcode.com/problems/ugly-number-iii/](https://leetcode.com/problems/ugly-number-iii/)
- **YouTube Solution:** [Watch Full Walkthrough on YouTube](https://youtu.be/Uu2x7XmXQxQ)

---

## 💡 Problem Summary

An **ugly number** is a positive integer that is divisible by `a`, `b`, or `c`.

Given four integers `n`, `a`, `b`, and `c`, return the $n^{\text{th}}$ **ugly number**.

---

### 🧪 Example Walkthrough

#### Example 1:
- **Input:** `n = 3, a = 2, b = 3, c = 5`
- **Output:** `4`
- **Explanation:** The ugly numbers are `2, 3, 4, 5, 6, 8, 9, 10, ...`. The $3^{\text{rd}}$ is `4`.

#### Example 2:
- **Input:** `n = 4, a = 2, b = 3, c = 4`
- **Output:** `6`
- **Explanation:** The ugly numbers are `2, 3, 4, 6, 8, 9, 10, 12, ...`. The $4^{\text{th}}$ is `6`.

#### Example 3:
- **Input:** `n = 5, a = 2, b = 11, c = 13`
- **Output:** `10`
- **Explanation:** The ugly numbers are `2, 4, 6, 8, 10, 11, 12, 13, ...`. The $5^{\text{th}}$ is `10`.

---

### 🔒 Constraints

- $1 \le n, a, b, c \le 10^9$
- $1 \le a \times b \times c \le 10^{18}$
- It is guaranteed that the result will be in range $[1, 2 \times 10^9]$.

---

## 🧠 Algorithmic Approach & Key Observations

### 1. Monotonicity & Binary Search on Answer
- Let $f(x)$ represent the number of positive integers $\le x$ that are divisible by at least one of $a$, $b$, or $c$.
- Notice that $f(x)$ is **monotonically non-decreasing**: as $x$ increases, $f(x)$ never decreases.
- We want the smallest positive integer $x \in [1, 2 \times 10^9]$ such that $f(x) \ge n$.
- Therefore, we can apply **Binary Search on Answer** (`lo = 1`, `hi = 2_000_000_000L`) to find the lower bound where $f(\text{mid}) \ge n$.

### 2. Counting Multiples via Inclusion-Exclusion Principle
- In range $[1, \text{mid}]$, the count of numbers divisible by any integer $k$ is $\lfloor \frac{\text{mid}}{k} \rfloor$.
- To avoid double-counting numbers divisible by two or three of $\{a, b, c\}$, we apply the 3-set **Inclusion-Exclusion Principle**:
  $$f(\text{mid}) = \left\lfloor\frac{\text{mid}}{a}\right\rfloor + \left\lfloor\frac{\text{mid}}{b}\right\rfloor + \left\lfloor\frac{\text{mid}}{c}\right\rfloor - \left\lfloor\frac{\text{mid}}{\text{lcm}(a, b)}\right\rfloor - \left\lfloor\frac{\text{mid}}{\text{lcm}(a, c)}\right\rfloor - \left\lfloor\frac{\text{mid}}{\text{lcm}(b, c)}\right\rfloor + \left\lfloor\frac{\text{mid}}{\text{lcm}(a, b, c)}\right\rfloor$$

### 3. Overflow-Safe LCM Precomputation
- Computing $\text{lcm}(x, y)$ as `(x * y) / gcd(x, y)` could risk 64-bit integer overflow if $x \times y > 9 \times 10^{18}$ (e.g., $\text{lcm}(a,b) \times c$).
- By dividing before multiplying—`(x / gcd(x, y)) * y`—and using 64-bit integers (`long` in Java, `long long` in C++, `BigInt` in JavaScript), we safely prevent overflow across all constraints ($a \times b \times c \le 10^{18}$).

---

## ⏱️ Complexity Analysis

| Metric | Complexity | Description |
| :--- | :---: | :--- |
| **Time Complexity** | $\mathcal{O}(\log(\max(a,b,c)) + \log(2 \times 10^9))$ | Precomputing `ab`, `ac`, `bc`, and `abc` via Euclidean GCD takes $\mathcal{O}(\log(\max(a, b, c)))$ steps ($\le 60$ steps). Binary search halves $[1, 2 \times 10^9]$ in at most $\lceil \log_2(2 \times 10^9) \rceil = 31$ iterations, each evaluating the 7-term Inclusion-Exclusion formula in $\mathcal{O}(1)$ time (`0 ms` runtime, Beats `100.00%` Java). |
| **Space Complexity** | $\mathcal{O}(1)$ data / $\mathcal{O}(\log(\min(a,b,c)))$ stack | Uses only 11 scalar 64-bit integer variables (`88 bytes`) with zero arrays or heap structures. The recursive `gcd` call uses at most $\sim 30$ stack frames during initial setup (strictly $\mathcal{O}(1)$ if written iteratively). |

---

## 💻 Multi-Language Source Code

### Java (JDK 17)
```java
/**
 * Problem: LeetCode 1201 - Ugly Number III
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int nthUglyNumber(int n, int a, int b, int c) {
        long A = a, B = b, C = c;

        long ab = lcm(A, B);
        long ac = lcm(A, C);
        long bc = lcm(B, C);
        long abc = lcm(ab, C);

        long lo = 1, hi = 2_000_000_000L;

        while (lo < hi) {
            long mid = lo + (hi - lo) / 2;

            // mid tak kitne ugly numbers hain (inclusion-exclusion)
            long count = mid / A + mid / B + mid / C
                       - mid / ab - mid / ac - mid / bc
                       + mid / abc;

            if (count >= n) hi = mid;
            else lo = mid + 1;
        }

        return (int) lo;
    }

    private long gcd(long x, long y) {
        return y == 0 ? x : gcd(y, x % y);
    }

    private long lcm(long x, long y) {
        return x / gcd(x, y) * y;
    }
}
```

### Python (Python 3)
```python
"""
Problem: LeetCode 1201 - Ugly Number III
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
import math


class Solution:
    def nthUglyNumber(self, n: int, a: int, b: int, c: int) -> int:
        def lcm(x: int, y: int) -> int:
            return x * y // math.gcd(x, y)

        ab = lcm(a, b)
        ac = lcm(a, c)
        bc = lcm(b, c)
        abc = lcm(ab, c)

        lo, hi = 1, 2_000_000_000
        while lo < hi:
            mid = lo + (hi - lo) // 2
            count = (
                mid // a + mid // b + mid // c
                - mid // ab - mid // ac - mid // bc
                + mid // abc
            )
            if count >= n:
                hi = mid
            else:
                lo = mid + 1
        return lo
```

### C++ (C++20)
```cpp
/**
 * Problem: LeetCode 1201 - Ugly Number III
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
        long long ab = lcm(A, B);
        long long ac = lcm(A, C);
        long long bc = lcm(B, C);
        long long abc = lcm(ab, C);

        long long lo = 1, hi = 2000000000LL;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            long long count = mid / A + mid / B + mid / C
                            - mid / ab - mid / ac - mid / bc
                            + mid / abc;
            if (count >= n) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return static_cast<int>(lo);
    }

private:
    long long gcd(long long x, long long y) {
        return y == 0 ? x : gcd(y, x % y);
    }

    long long lcm(long long x, long long y) {
        return x / gcd(x, y) * y;
    }
};
```

### JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 1201 - Ugly Number III
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number} n
 * @param {number} a
 * @param {number} b
 * @param {number} c
 * @return {number}
 */
var nthUglyNumber = function(n, a, b, c) {
    const gcd = (x, y) => (y === 0n ? x : gcd(y, x % y));
    const lcm = (x, y) => (x / gcd(x, y)) * y;

    const A = BigInt(a);
    const B = BigInt(b);
    const C = BigInt(c);
    const N = BigInt(n);

    const ab = lcm(A, B);
    const ac = lcm(A, C);
    const bc = lcm(B, C);
    const abc = lcm(ab, C);

    let lo = 1n;
    let hi = 2000000000n;

    while (lo < hi) {
        const mid = lo + (hi - lo) / 2n;
        const count = mid / A + mid / B + mid / C
                    - mid / ab - mid / ac - mid / bc
                    + mid / abc;
        if (count >= N) {
            hi = mid;
        } else {
            lo = mid + 1n;
        }
    }

    return Number(lo);
};
```

---

## 🌐 Connect & Follow CodeByTushu

- 📺 **YouTube Channel:** [@codebytushu](https://www.youtube.com/@codebytushu)
- 🌐 **Official Solutions Portal:** [https://codebytushu.com/Leetcode/](https://codebytushu.com/Leetcode/)
- 🐙 **GitHub Repository:** [CodeByTushu-LeetCode-Solutions](https://github.com/CodeByTushu/CodeByTushu-LeetCode-Solutions)
- 💼 **LinkedIn Profile:** [CodeByTushu LinkedIn](https://www.linkedin.com/company/codebytushu/)
- 📸 **Instagram:** [@codebytushu](https://instagram.com/codebytushu/)
