// CSES - Meet in the Middle
// https://cses.fi/problemset/task/1628
//
// Approach:
//   Given numElements values (numElements <= 40) and a target sum targetSum,
//   count the number of subsets that sum to exactly targetSum.
//
//   With numElements up to 40, brute-forcing all 2^40 subsets is too slow.
//   Instead we split the array into two halves of size ~20 each. We enumerate
//   all subset sums for the left half and store them in a sorted list. Then
//   for each subset sum of the right half, we binary search for the
//   complementary value in the left half's list and count the matches.
//
// Time:  O(2^(n/2) * log(2^(n/2))) = O(n * 2^(n/2))
// Space: O(2^(n/2))

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements;
    long long targetSum;
    cin >> numElements >> targetSum;

    vector<long long> values(numElements);
    for (int i = 0; i < numElements; i++) {
        cin >> values[i];
    }

    // split array into two halves for meet-in-the-middle
    int leftSize = numElements / 2;
    int rightSize = numElements - leftSize;

    // enumerate all subset sums of the left half
    vector<long long> leftSums;
    leftSums.reserve(1 << leftSize);
    for (int bitmask = 0; bitmask < (1 << leftSize); bitmask++) {
        long long subsetSum = 0;
        for (int bit = 0; bit < leftSize; bit++) {
            // include this element if the bit-th position is set
            if (bitmask & (1 << bit)) {
                subsetSum += values[bit];
            }
        }
        leftSums.push_back(subsetSum);
    }

    // sort left sums so we can binary search for complements
    sort(leftSums.begin(), leftSums.end());

    // enumerate all subset sums of the right half and count matching pairs
    long long totalCount = 0;
    for (int bitmask = 0; bitmask < (1 << rightSize); bitmask++) {
        long long subsetSum = 0;
        for (int bit = 0; bit < rightSize; bit++) {
            // right half elements start at index leftSize
            if (bitmask & (1 << bit)) {
                subsetSum += values[leftSize + bit];
            }
        }
        // we need a left subset summing to exactly (targetSum - subsetSum)
        long long complementNeeded = targetSum - subsetSum;

        // count occurrences of complementNeeded in leftSums via binary search
        totalCount += upper_bound(leftSums.begin(), leftSums.end(), complementNeeded)
                    - lower_bound(leftSums.begin(), leftSums.end(), complementNeeded);
    }

    cout << totalCount << "\n";
    return 0;
}
