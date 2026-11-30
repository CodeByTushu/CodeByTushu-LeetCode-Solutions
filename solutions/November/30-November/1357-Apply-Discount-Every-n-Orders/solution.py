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
