// Problem: Stick Lengths
// Link: https://cses.fi/problemset/task/1074
//
// Approach:
// Make all sticks the same length with minimum total cost.
// The optimal target is the median, which minimizes the sum of absolute deviations.
// Sort the array, pick the middle element, and sum up all costs.
// Time: O(n log n)

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numSticks;
    cin >> numSticks;

    vector<long long> stickLengths(numSticks);
    for (int i = 0; i < numSticks; i++) cin >> stickLengths[i];

    sort(stickLengths.begin(), stickLengths.end());

    // The median minimizes total absolute deviation
    long long targetLength = stickLengths[numSticks / 2];
    long long totalCost = 0;
    for (int i = 0; i < numSticks; i++) {
        totalCost += abs(stickLengths[i] - targetLength);
    }

    cout << totalCost << "\n";
    return 0;
}
