/*
 * Problem: Frog 1
 * Source:  AtCoder DP Contest A - https://atcoder.jp/contests/dp/tasks/dp_a
 *
 * Task:    There are n stones with heights. A frog starts on stone 1 and
 *          wants to reach stone n. It can jump 1 or 2 stones forward,
 *          paying |h[i] - h[j]| cost. Find the minimum total cost.
 *
 * Approach:
 *   State:      minCost[i] = minimum cost to reach stone i
 *   Transition: minCost[i] = min(minCost[i-1] + |h[i]-h[i-1]|,
 *                                minCost[i-2] + |h[i]-h[i-2]|)
 *   Base case:  minCost[0] = 0 (frog starts on stone 0)
 *
 * Time:  O(n)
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

    int numStones;
    cin >> numStones;

    vector<int> stoneHeight(numStones);
    for (int &h : stoneHeight) cin >> h;

    // minCost[i] = minimum cost for frog to reach stone i
    vector<int> minCost(numStones, 1e9);
    minCost[0] = 0;

    for (int i = 1; i < numStones; i++) {
        // Jump from stone i-1 (always possible)
        minCost[i] = minCost[i - 1] + abs(stoneHeight[i] - stoneHeight[i - 1]);

        // Jump from stone i-2 (possible when i >= 2)
        if (i >= 2) {
            int costFromTwo = minCost[i - 2] + abs(stoneHeight[i] - stoneHeight[i - 2]);
            minCost[i] = min(minCost[i], costFromTwo);
        }
    }

    cout << minCost[numStones - 1] << "\n";
    return 0;
}
