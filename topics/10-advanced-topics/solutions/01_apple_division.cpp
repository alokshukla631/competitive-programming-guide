// CSES - Apple Division
// https://cses.fi/problemset/task/1623
//
// Approach:
//   We have numApples apples (numApples <= 20) and need to divide them into
//   two groups minimizing the absolute difference of group sums.
//
//   Since numApples <= 20, we can iterate over all 2^numApples subsets using
//   a bitmask. For each subset, compute the sum of elements in the subset.
//   The other group gets the remaining elements. The difference is
//   |totalWeight - 2 * subsetSum|. We track the minimum such difference.
//
// Time:  O(2^n)
// Space: O(n)

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numApples;
    cin >> numApples;

    vector<long long> weights(numApples);
    long long totalWeight = 0;
    for (int i = 0; i < numApples; i++) {
        cin >> weights[i];
        totalWeight += weights[i];
    }

    // worst case: one group is empty, difference equals totalWeight
    long long bestDifference = totalWeight;

    // iterate over all 2^numApples subsets using bitmask
    for (int bitmask = 0; bitmask < (1 << numApples); bitmask++) {
        long long subsetSum = 0;
        for (int bit = 0; bit < numApples; bit++) {
            // check if bit-th apple is included in this subset
            if (bitmask & (1 << bit)) {
                subsetSum += weights[bit];
            }
        }
        // difference between two groups: |totalWeight - 2 * subsetSum|
        bestDifference = min(bestDifference, abs(totalWeight - 2 * subsetSum));
    }

    cout << bestDifference << "\n";
    return 0;
}
