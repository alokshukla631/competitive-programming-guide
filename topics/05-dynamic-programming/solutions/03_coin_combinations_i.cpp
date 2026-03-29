/*
 * Problem: Coin Combinations I
 * Source:  CSES - https://cses.fi/problemset/task/1635
 *
 * Task:    Count the number of ways to make sum x using given coins.
 *          Order matters (1+2 and 2+1 are different).
 *
 * Approach:
 *   This is an "ordered" coin change: for each sum, try every coin.
 *   Because the sum loop is outer and coin loop is inner, different
 *   orderings of the same coins are counted separately.
 *
 *   State:      orderedWays[s] = number of ordered ways to form sum s
 *   Transition: orderedWays[s] += orderedWays[s - coin] for each coin
 *   Base case:  orderedWays[0] = 1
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

    // orderedWays[s] = number of sequences of coins that sum to s
    vector<long long> orderedWays(targetSum + 1, 0);
    orderedWays[0] = 1;

    for (int currentSum = 1; currentSum <= targetSum; currentSum++) {
        for (int coin : coinValue) {
            if (coin <= currentSum) {
                orderedWays[currentSum] = (orderedWays[currentSum] + orderedWays[currentSum - coin]) % MOD;
            }
        }
    }

    cout << orderedWays[targetSum] << "\n";
    return 0;
}
