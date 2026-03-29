/*
 * Problem: Minimizing Coins
 * Source:  CSES - https://cses.fi/problemset/task/1634
 *
 * Task:    Given n coin denominations, find the minimum number of coins
 *          to make sum x. Each coin can be used unlimited times.
 *
 * Approach:
 *   State:      minCoins[s] = minimum coins needed to make sum s
 *   Transition: minCoins[s] = min(minCoins[s - coin] + 1) for each coin
 *   Base case:  minCoins[0] = 0
 *   Answer:     minCoins[targetSum], or -1 if unreachable.
 *
 * Time:  O(numCoins * targetSum)
 * Space: O(targetSum)
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numCoins, targetSum;
    cin >> numCoins >> targetSum;

    vector<int> coinValue(numCoins);
    for (int &coin : coinValue) cin >> coin;

    const int INF = 1e9;
    // minCoins[s] = fewest coins needed to form exactly sum s
    vector<int> minCoins(targetSum + 1, INF);
    minCoins[0] = 0;

    for (int currentSum = 1; currentSum <= targetSum; currentSum++) {
        for (int coin : coinValue) {
            if (coin <= currentSum && minCoins[currentSum - coin] != INF) {
                minCoins[currentSum] = min(minCoins[currentSum], minCoins[currentSum - coin] + 1);
            }
        }
    }

    cout << (minCoins[targetSum] == INF ? -1 : minCoins[targetSum]) << "\n";
    return 0;
}
