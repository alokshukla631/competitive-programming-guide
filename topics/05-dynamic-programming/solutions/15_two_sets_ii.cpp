/*
 * Problem: Two Sets II
 * Source:  CSES - https://cses.fi/problemset/task/1093
 *
 * Task:    Count the number of ways to divide {1, 2, ..., n} into two
 *          subsets of equal sum. If the total sum is odd, the answer is 0.
 *
 * Approach:
 *   The total sum is n*(n+1)/2. If it's odd, no valid split exists.
 *   Otherwise, we need to count subsets of {1..n} that sum to halfSum.
 *   This is a subset-sum counting problem.
 *
 *   We only consider elements 1..n-1 (element n is forced into whichever
 *   set needs it), which avoids counting each partition twice.
 *
 *   State:      waysToForm[s] = number of subsets of {1..n-1} summing to s
 *   Transition: waysToForm[s] += waysToForm[s - i]  for each i in {1..n-1}
 *   Base case:  waysToForm[0] = 1
 *
 * Time:  O(n^3)  (n elements, each with sum up to n^2/2)
 * Space: O(n^2)
 */

#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements;
    cin >> numElements;

    long long totalSum = (long long)numElements * (numElements + 1) / 2;

    // If total sum is odd, cannot split into two equal halves
    if (totalSum % 2 != 0) {
        cout << 0 << "\n";
        return 0;
    }

    int halfSum = totalSum / 2;

    // waysToForm[s] = number of subsets of {1..n-1} that sum to exactly s
    vector<long long> waysToForm(halfSum + 1, 0);
    waysToForm[0] = 1;

    // Only use elements 1 to n-1 to avoid counting each partition twice
    for (int element = 1; element <= numElements - 1; element++) {
        // Process in reverse for 0/1 subset selection
        for (int s = halfSum; s >= element; s--) {
            waysToForm[s] = (waysToForm[s] + waysToForm[s - element]) % MOD;
        }
    }

    cout << waysToForm[halfSum] << "\n";
    return 0;
}
