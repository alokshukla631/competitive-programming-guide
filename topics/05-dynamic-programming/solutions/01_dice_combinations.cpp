/*
 * Problem: Dice Combinations
 * Source:  CSES - https://cses.fi/problemset/task/1633
 *
 * Task:    Count the number of ways to make sum n using dice rolls 1-6.
 *
 * Approach:
 *   State:      ways[i] = number of ways to form sum i
 *   Transition: ways[i] = ways[i-1] + ways[i-2] + ... + ways[i-6]
 *               (for each face value we could have rolled last)
 *   Base case:  ways[0] = 1 (one way to make sum 0: roll nothing)
 *
 * Time:  O(n)
 * Space: O(n)
 */

#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int targetSum;
    cin >> targetSum;

    // ways[i] = number of distinct dice roll sequences that sum to i
    vector<long long> ways(targetSum + 1, 0);
    ways[0] = 1;

    for (int currentSum = 1; currentSum <= targetSum; currentSum++) {
        for (int face = 1; face <= 6 && face <= currentSum; face++) {
            ways[currentSum] = (ways[currentSum] + ways[currentSum - face]) % MOD;
        }
    }

    cout << ways[targetSum] << "\n";
    return 0;
}
