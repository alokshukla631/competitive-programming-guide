/*
 * Problem: Coin Combinations II
 * Source:  CSES - https://cses.fi/problemset/task/1636
 *
 * Task:    Count the number of ways to make sum x using given coins.
 *          Order does NOT matter (1+2 and 2+1 are the same).
 *
 * Approach:
 *   This is the "unordered" coin change (classic combination sum).
 *   The key difference from Coin Combinations I: iterate coins in the
 *   outer loop and sums in the inner loop. This ensures each coin type
 *   is considered in a fixed order, avoiding duplicate orderings.
 *
 *   State:      unorderedWays[s] = number of unordered ways to form sum s
 *   Transition: for each coin: unorderedWays[s] += unorderedWays[s - coin]
 *   Base case:  unorderedWays[0] = 1
 *
 * Time:  O(numCoins * targetSum)
 * Space: O(targetSum)
 */

#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numCoins, targetSum;
    cin >> numCoins >> targetSum;

    vector<int> coinValue(numCoins);
    for (int &coin : coinValue) cin >> coin;

    // unorderedWays[s] = number of multisets of coins that sum to s
    vector<long long> unorderedWays(targetSum + 1, 0);
    unorderedWays[0] = 1;

    // Outer loop over coins ensures each combination is counted once
    for (int coin : coinValue) {
        for (int currentSum = coin; currentSum <= targetSum; currentSum++) {
            unorderedWays[currentSum] = (unorderedWays[currentSum] + unorderedWays[currentSum - coin]) % MOD;
        }
    }

    cout << unorderedWays[targetSum] << "\n";
    return 0;
}
