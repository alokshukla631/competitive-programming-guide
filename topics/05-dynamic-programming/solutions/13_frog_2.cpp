/*
 * Problem: Frog 2
 * Source:  AtCoder DP Contest B - https://atcoder.jp/contests/dp/tasks/dp_b
 *
 * Task:    Same as Frog 1, but the frog can jump 1 to k stones forward.
 *          Find the minimum total cost to reach stone n.
 *
 * Approach:
 *   Generalization of Frog 1 to jumps of length 1..maxJump.
 *
 *   State:      minCost[i] = minimum cost to reach stone i
 *   Transition: minCost[i] = min over j in [1..k] of
 *               (minCost[i-j] + |h[i]-h[i-j]|) where i-j >= 0
 *   Base case:  minCost[0] = 0
 *
 * Time:  O(n * k)
 * Space: O(n)
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numStones, maxJump;
    cin >> numStones >> maxJump;

    vector<int> stoneHeight(numStones);
    for (int &h : stoneHeight) cin >> h;

    // minCost[i] = minimum cost for frog to reach stone i
    vector<int> minCost(numStones, 1e9);
    minCost[0] = 0;

    for (int i = 1; i < numStones; i++) {
        // Try every valid jump distance from 1 to maxJump
        for (int jump = 1; jump <= maxJump && jump <= i; jump++) {
            int landingCost = minCost[i - jump] + abs(stoneHeight[i] - stoneHeight[i - jump]);
            minCost[i] = min(minCost[i], landingCost);
        }
    }

    cout << minCost[numStones - 1] << "\n";
    return 0;
}
