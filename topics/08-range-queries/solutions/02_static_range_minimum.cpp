/*
 * CSES - Static Range Minimum Queries
 * https://cses.fi/problemset/task/1647
 *
 * Approach: Sparse Table
 * Precompute minimums for all ranges of length 2^k using dynamic programming.
 * sparseTable[k][i] = minimum of the range starting at index i with length 2^k.
 * For a query (left, right), find the largest k such that 2^k <= (right - left + 1),
 * then answer = min(sparseTable[k][left], sparseTable[k][right - 2^k + 1]).
 * O(n log n) build time, O(1) per query.
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements, numQueries;
    cin >> numElements >> numQueries;

    // Determine the maximum power of 2 needed
    int maxLog = 0;
    while ((1 << (maxLog + 1)) <= numElements) {
        maxLog++;
    }

    // sparseTable[k][i] = minimum value in the range [i, i + 2^k - 1]
    vector<vector<int>> sparseTable(maxLog + 1, vector<int>(numElements + 1));

    // Base case: ranges of length 1 (k = 0)
    for (int i = 1; i <= numElements; i++) {
        cin >> sparseTable[0][i];
    }

    // Fill the table: combine two halves of length 2^(k-1) to form length 2^k
    for (int k = 1; k <= maxLog; k++) {
        for (int i = 1; i + (1 << k) - 1 <= numElements; i++) {
            sparseTable[k][i] = min(sparseTable[k - 1][i],
                                    sparseTable[k - 1][i + (1 << (k - 1))]);
        }
    }

    // Precompute floor(log2(x)) for all possible range lengths
    vector<int> floorLog(numElements + 1, 0);
    for (int i = 2; i <= numElements; i++) {
        floorLog[i] = floorLog[i / 2] + 1;
    }

    // Answer each query using the overlap-friendly property of min
    while (numQueries--) {
        int left, right;
        cin >> left >> right;

        int rangeLength = right - left + 1;
        int k = floorLog[rangeLength];

        // Two overlapping ranges of length 2^k cover [left, right]
        int answer = min(sparseTable[k][left],
                         sparseTable[k][right - (1 << k) + 1]);
        cout << answer << "\n";
    }

    return 0;
}
