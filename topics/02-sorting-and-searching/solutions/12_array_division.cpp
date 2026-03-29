// Problem: Array Division
// Link: https://cses.fi/problemset/task/1085
//
// Approach:
// Binary search on the answer. We want to split the array into numParts
// contiguous subarrays minimizing the maximum subarray sum.
//
// For a candidate maximum sum S, greedily scan left to right:
// accumulate elements into the current part, start a new part when adding
// the next element would exceed S. Count how many parts are needed.
// If partsNeeded <= numParts, then S is feasible.
//
// Search range: lo = max element, hi = total sum.
// Time: O(n log(sum))

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements, numParts;
    cin >> numElements >> numParts;

    vector<long long> values(numElements);
    long long lowerBound = 0, upperBound = 0;
    for (int i = 0; i < numElements; i++) {
        cin >> values[i];
        lowerBound = max(lowerBound, values[i]);  // can't go below the largest single element
        upperBound += values[i];                   // upper bound is the entire array sum
    }

    while (lowerBound < upperBound) {
        long long midSum = lowerBound + (upperBound - lowerBound) / 2;

        // Check: can we split into <= numParts parts with each part sum <= midSum?
        int partsNeeded = 1;
        long long currentPartSum = 0;
        for (int i = 0; i < numElements; i++) {
            if (currentPartSum + values[i] > midSum) {
                partsNeeded++;
                currentPartSum = values[i];
            } else {
                currentPartSum += values[i];
            }
        }

        if (partsNeeded <= numParts) {
            upperBound = midSum;
        } else {
            lowerBound = midSum + 1;
        }
    }

    cout << lowerBound << "\n";
    return 0;
}
