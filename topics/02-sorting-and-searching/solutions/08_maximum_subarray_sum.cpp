// Problem: Maximum Subarray Sum
// Link: https://cses.fi/problemset/task/1643
//
// Approach:
// Kadane's algorithm. At each position, decide whether to extend the current
// subarray or start fresh from the current element.
// currentSum = max(value, currentSum + value)
// Track the best sum seen across all positions.
// Time: O(n)
//
// Note: We must pick at least one element, so initialize bestSum to LLONG_MIN.

#include <iostream>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements;
    cin >> numElements;

    long long bestSum = LLONG_MIN, currentSum = 0;
    for (int i = 0; i < numElements; i++) {
        long long value;
        cin >> value;

        // Either extend the running subarray or start a new one here
        currentSum = max(value, currentSum + value);
        bestSum = max(bestSum, currentSum);
    }

    cout << bestSum << "\n";
    return 0;
}
