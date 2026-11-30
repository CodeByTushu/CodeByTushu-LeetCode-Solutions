# LeetCode 1357: Apply Discount Every n Orders

- **Publication Date:** 30 November 2026
- **Difficulty:** Medium
- **Problem Link:** [https://leetcode.com/problems/apply-discount-every-n-orders/](https://leetcode.com/problems/apply-discount-every-n-orders/)
- **YouTube Solution:** [Watch Full Walkthrough on YouTube](https://youtu.be/w3gtd0eG1rE)

---

## 💡 Problem Summary

There is a supermarket that is frequented by many customers. The products sold at the supermarket are represented as two parallel integer arrays `products` and `prices`, where the $i^{\text{th}}$ product has an ID of `products[i]` and a price of `prices[i]`.

When a customer is paying, their bill is represented as two parallel integer arrays `product` and `amount`, where the $j^{\text{th}}$ product they purchased has an ID of `product[j]`, and `amount[j]` is how much of the product they bought. Their subtotal is calculated as the sum of each $\text{amount}[j] \times (\text{price of the } j^{\text{th}} \text{ product})$.

The supermarket decided to have a sale. Every $n^{\text{th}}$ customer paying for their groceries will be given a percentage discount. The discount amount is given by `discount`, where they will be given `discount` percent off their subtotal. More formally, if their subtotal is `bill`, then they would actually pay $\text{bill} \times \frac{100 - \text{discount}}{100}$.

Implement the `Cashier` class:

- `Cashier(int n, int discount, int[] products, int[] prices)` Initializes the object with `n`, the `discount`, and the `products` and their `prices`.
- `double getBill(int[] product, int[] amount)` Returns the final total of the bill with the discount applied (if any). Answers within $10^{-5}$ of the actual value will be accepted.

---

### 🧪 Example Walkthrough

#### Example 1:

**Input:**
```text
["Cashier","getBill","getBill","getBill","getBill","getBill","getBill","getBill"]
[[3,50,[1,2,3,4,5,6,7],[100,200,300,400,300,200,100]],
 [[1,2],[1,2]],
 [[3,7],[10,10]],
 [[1,2,3,4,5,6,7],[1,1,1,1,1,1,1]],
 [[4],[10]],
 [[7,3],[10,10]],
 [[7,5,3,1,6,4,2],[10,10,10,9,9,9,7]],
 [[2,3,5],[5,3,2]]]
```

**Output:**
```text
[null, 500.0, 4000.0, 800.0, 4000.0, 4000.0, 7350.0, 2500.0]
```

**Explanation:**
```text
Cashier cashier = new Cashier(3, 50, [1,2,3,4,5,6,7], [100,200,300,400,300,200,100]);

cashier.getBill([1,2], [1,2]); 
// Customer 1: bill = 1 * 100 + 2 * 200 = 500.0. No discount. Return 500.0.

cashier.getBill([3,7], [10,10]); 
// Customer 2: bill = 10 * 300 + 10 * 100 = 4000.0. No discount. Return 4000.0.

cashier.getBill([1,2,3,4,5,6,7], [1,1,1,1,1,1,1]); 
// Customer 3: 3rd customer -> 50% discount applies!
// Original bill = 100 + 200 + 300 + 400 + 300 + 200 + 100 = 1600.
// Discounted bill = 1600 * (100 - 50) / 100 = 800.0. Return 800.0.

cashier.getBill([4], [10]); 
// Customer 4: bill = 10 * 400 = 4000.0. No discount. Return 4000.0.

cashier.getBill([7,3], [10,10]); 
// Customer 5: bill = 10 * 100 + 10 * 300 = 4000.0. No discount. Return 4000.0.

cashier.getBill([7,5,3,1,6,4,2], [10,10,10,9,9,9,7]); 
// Customer 6: 6th customer -> 50% discount applies!
// Original bill = 14700.
// Discounted bill = 14700 * (100 - 50) / 100 = 7350.0. Return 7350.0.

cashier.getBill([2,3,5], [5,3,2]); 
// Customer 7: bill = 5 * 200 + 3 * 300 + 2 * 300 = 2500.0. No discount. Return 2500.0.
```

---

### 🔒 Constraints

- $1 \le n \le 10^4$
- $0 \le \text{discount} \le 100$
- $1 \le \text{products.length} \le 200$
- $\text{prices.length} == \text{products.length}$
- $1 \le \text{products}[i] \le 200$
- $1 \le \text{prices}[i] \le 1000$
- The elements in `products` are **unique**.
- $1 \le \text{product.length} \le \text{products.length}$
- $\text{amount.length} == \text{product.length}$
- $\text{product}[j]$ exists in `products`.
- $1 \le \text{amount}[j] \le 1000$
- The elements of `product` are **unique**.
- At most $1000$ calls will be made to `getBill`.
- Answers within $10^{-5}$ of the actual value will be accepted.

---

## 🧠 Algorithmic Approach & Key Observations

### 1. Catalog Lookup via Hash Table
- In the constructor, we receive product IDs and their respective prices.
- Since product IDs are arbitrary positive integers (or up to 200), we store the mapping $\text{product} \to \text{price}$ in a **Hash Map** (`Map<Integer, Integer>` in Java, dictionary in Python, `unordered_map` in C++, `Map` in JavaScript).
- This ensures that during any billing transaction, looking up the unit price of any item takes constant time $\mathcal{O}(1)$ on average.

### 2. Transaction Counter & Discount Condition
- We maintain a scalar counter `count` initialized to `0`.
- Each time `getBill` is invoked, we increment `count++`.
- To check if the current customer qualifies for the discount, we evaluate the modulo condition:
  $$\text{count} \pmod n == 0$$
- If true, the customer is the $n^{\text{th}}, 2n^{\text{th}}, 3n^{\text{th}}, \dots$ customer and receives `discount`% off their subtotal.

### 3. Exact Subtotal & Discount Calculation
- For each item $j$ purchased:
  $$\text{bill} = \sum_{j=0}^{k-1} \text{amount}[j] \times \text{priceMap}[\text{product}[j]]$$
- If the discount condition holds:
  $$\text{finalBill} = \text{bill} \times \frac{100 - \text{discount}}{100.0}$$
- Otherwise, the full subtotal is returned as a floating-point value.
- To prevent 32-bit integer overflow when accumulating large amounts and prices, 64-bit integer accumulators (`long` in Java/C++) are used before converting to `double`.

---

## ⏱️ Complexity Analysis

| Metric | Complexity | Description |
| :--- | :---: | :--- |
| **Constructor Time** | $\mathcal{O}(P)$ | Populating the hash table with $P$ product prices takes linear time, where $P \le 200$. |
| **`getBill` Time** | $\mathcal{O}(K)$ | For each customer transaction of $K$ items ($K \le P \le 200$), looking up prices in the hash map takes $\mathcal{O}(1)$ average time per item. Total time per transaction is $\mathcal{O}(K)$. |
| **Total Query Time** | $\mathcal{O}(P + M \times K)$ | With at most $M = 1000$ calls, total operations are at most $200 + 1000 \times 200 \approx 200,200$, executing in under $\sim 120\text{ ms}$. |
| **Auxiliary Space** | $\mathcal{O}(P)$ | The hash map stores $P \le 200$ key-value pairs, requiring negligible heap memory ($< 8\text{ KB}$). Each `getBill` call operates in $\mathcal{O}(1)$ auxiliary space. |

---

## 💻 Multi-Language Source Code

### Java (JDK 17)
```java
/**
 * Problem: LeetCode 1357 - Apply Discount Every n Orders
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.HashMap;
import java.util.Map;

class Cashier {
    private int n;
    private int discount;
    private int count;
    private Map<Integer, Integer> priceMap;

    public Cashier(int n, int discount, int[] products, int[] prices) {
        this.n = n;
        this.discount = discount;
        this.count = 0;
        priceMap = new HashMap<>();
        for (int i = 0; i < products.length; i++) {
            priceMap.put(products[i], prices[i]);
        }
    }

    public double getBill(int[] product, int[] amount) {
        count++;

        long bill = 0;
        for (int i = 0; i < product.length; i++) {
            bill += (long) amount[i] * priceMap.get(product[i]);
        }

        // Har n-th customer ko discount milta hai
        if (count % n == 0) {
            return bill * (100 - discount) / 100.0;
        }
        return (double) bill;
    }
}

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj.getBill(product,amount);
 */
```

### Python (Python 3)
```python
"""
Problem: LeetCode 1357 - Apply Discount Every n Orders
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
class Cashier:
    def __init__(self, n: int, discount: int, products: list[int], prices: list[int]):
        self.n = n
        self.discount = discount
        self.count = 0
        self.price_map = {prod: price for prod, price in zip(products, prices)}

    def getBill(self, product: list[int], amount: list[int]) -> float:
        self.count += 1
        bill = sum(amt * self.price_map[p] for p, amt in zip(product, amount))
        if self.count % self.n == 0:
            return bill * (100 - self.discount) / 100.0
        return float(bill)
```

### C++ (C++20)
```cpp
/**
 * Problem: LeetCode 1357 - Apply Discount Every n Orders
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <unordered_map>

using namespace std;

class Cashier {
private:
    int n;
    int discount;
    int count;
    unordered_map<int, int> priceMap;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->count = 0;
        for (size_t i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        count++;
        long long bill = 0;
        for (size_t i = 0; i < product.size(); i++) {
            bill += (long long) amount[i] * priceMap[product[i]];
        }
        if (count % n == 0) {
            return bill * (100.0 - discount) / 100.0;
        }
        return (double) bill;
    }
};
```

### JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 1357 - Apply Discount Every n Orders
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number} n
 * @param {number} discount
 * @param {number[]} products
 * @param {number[]} prices
 */
var Cashier = function(n, discount, products, prices) {
    this.n = n;
    this.discount = discount;
    this.count = 0;
    this.priceMap = new Map();
    for (let i = 0; i < products.length; i++) {
        this.priceMap.set(products[i], prices[i]);
    }
};

/** 
 * @param {number[]} product 
 * @param {number[]} amount
 * @return {number}
 */
Cashier.prototype.getBill = function(product, amount) {
    this.count++;
    let bill = 0;
    for (let i = 0; i < product.length; i++) {
        bill += amount[i] * this.priceMap.get(product[i]);
    }
    if (this.count % this.n === 0) {
        return (bill * (100 - this.discount)) / 100;
    }
    return bill;
};
```

---

## 🌐 Connect & Follow CodeByTushu

- 📺 **YouTube Channel:** [@codebytushu](https://www.youtube.com/@codebytushu)
- 🌐 **Official Solutions Portal:** [https://codebytushu.com/Leetcode/](https://codebytushu.com/Leetcode/)
- 🐙 **GitHub Repository:** [CodeByTushu-LeetCode-Solutions](https://github.com/CodeByTushu/CodeByTushu-LeetCode-Solutions)
- 💼 **LinkedIn Profile:** [CodeByTushu LinkedIn](https://www.linkedin.com/company/codebytushu/)
- 📸 **Instagram:** [@codebytushu](https://instagram.com/codebytushu/)
