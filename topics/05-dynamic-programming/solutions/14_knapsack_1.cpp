/*
 * Problem: Knapsack 1
 * Source:  AtCoder DP Contest D - https://atcoder.jp/contests/dp/tasks/dp_d
 *
 * Task:    Given n items each with weight and value, and a knapsack with
 *          capacity W, maximize the total value without exceeding the weight
 *          limit. Each item can be used at most once.
 *
 * Approach:
 *   Classic 0/1 knapsack with 1D DP array iterated in reverse.
 *
 *   State:      bestValue[w] = maximum value achievable with weight capacity w
 *   Transition: bestValue[w] = max(bestValue[w],
 *                                  bestValue[w - itemWeight] + itemValue)
 *   Base case:  bestValue[0] = 0
 *
 * Time:  O(numItems * maxCapacity)
 * Space: O(maxCapacity)
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numItems, maxCapacity;
    cin >> numItems >> maxCapacity;

    // bestValue[w] = maximum total value using at most weight w
    vector<long long> bestValue(maxCapacity + 1, 0);

    for (int i = 0; i < numItems; i++) {
        int itemWeight, itemValue;
        cin >> itemWeight >> itemValue;

        // Process in reverse to avoid using same item twice
        for (int w = maxCapacity; w >= itemWeight; w--) {
            bestValue[w] = max(bestValue[w], bestValue[w - itemWeight] + itemValue);
        }
    }

    cout << bestValue[maxCapacity] << "\n";
    return 0;
}
