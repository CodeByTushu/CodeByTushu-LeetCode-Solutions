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
