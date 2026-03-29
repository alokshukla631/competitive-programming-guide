/*
 * Problem: Longest Increasing Subsequence
 * Source:  CSES - https://cses.fi/problemset/task/1145
 *
 * Task:    Find the length of the longest strictly increasing subsequence.
 *
 * Approach:
 *   O(n log n) patience sorting with binary search.
 *   Maintain an array "tails" where tails[i] holds the smallest possible
 *   tail element of any increasing subsequence of length i+1.
 *   For each element, binary search for the first position in tails
 *   that is >= element, and replace it (or extend if element is larger
 *   than all current tails).
 *
 * Time:  O(n log n)
 * Space: O(n)
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements;
    cin >> numElements;

    vector<int> sequence(numElements);
    for (int &val : sequence) cin >> val;

    // tails[i] = smallest tail element of any increasing subsequence of length i+1
    vector<int> tails;

    for (int i = 0; i < numElements; i++) {
        // Find first position in tails where value >= sequence[i]
        auto insertPos = lower_bound(tails.begin(), tails.end(), sequence[i]);

        if (insertPos == tails.end()) {
            // sequence[i] extends the longest subsequence found so far
            tails.push_back(sequence[i]);
        } else {
            // Replace to keep the tail as small as possible
            *insertPos = sequence[i];
        }
    }

    int lisLength = tails.size();
    cout << lisLength << "\n";
    return 0;
}
