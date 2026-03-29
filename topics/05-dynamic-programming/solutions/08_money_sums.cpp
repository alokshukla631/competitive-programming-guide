/*
 * Problem: Money Sums
 * Source:  CSES - https://cses.fi/problemset/task/1745
 *
 * Task:    Given n coins, find all distinct sums that can be formed using
 *          a subset of the coins.
 *
 * Approach:
 *   Use a boolean DP array where reachable[s] indicates whether sum s
 *   can be formed. For each coin, iterate sums in reverse (0/1 style)
 *   and mark new reachable sums.
 *
 *   State:      reachable[s] = true if some subset sums to s
 *   Transition: reachable[s] |= reachable[s - coinValue[i]]
 *   Base case:  reachable[0] = true (empty subset)
 *
 * Time:  O(numCoins * totalSum)
 * Space: O(totalSum)
 */

#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numCoins;
    cin >> numCoins;

    vector<int> coinValue(numCoins);
    int totalSum = 0;
    for (int i = 0; i < numCoins; i++) {
        cin >> coinValue[i];
        totalSum += coinValue[i];
    }

    // reachable[s] = whether we can form sum s from some subset of coins
    vector<bool> reachable(totalSum + 1, false);
    reachable[0] = true;

    for (int i = 0; i < numCoins; i++) {
        // Process in reverse so each coin is used at most once
        for (int s = totalSum; s >= coinValue[i]; s--) {
            if (reachable[s - coinValue[i]]) {
                reachable[s] = true;
            }
        }
    }

    // Collect all positive reachable sums
    vector<int> possibleSums;
    for (int s = 1; s <= totalSum; s++) {
        if (reachable[s]) {
            possibleSums.push_back(s);
        }
    }

    cout << possibleSums.size() << "\n";
    for (int i = 0; i < (int)possibleSums.size(); i++) {
        if (i > 0) cout << " ";
        cout << possibleSums[i];
    }
    cout << "\n";

    return 0;
}
