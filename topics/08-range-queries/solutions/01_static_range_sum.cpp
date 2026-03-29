/*
 * CSES - Static Range Sum Queries
 * https://cses.fi/problemset/task/1646
 *
 * Approach: Prefix sums
 * Build a prefix sum array where prefixSum[i] = sum of elements from index 1 to i.
 * For each query (left, right), the answer is prefixSum[right] - prefixSum[left - 1].
 * O(n) build time, O(1) per query.
 */

#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements, numQueries;
    cin >> numElements >> numQueries;

    // prefixSum[i] stores the sum of the first i elements (1-indexed)
    vector<long long> prefixSum(numElements + 1, 0);
    for (int i = 1; i <= numElements; i++) {
        long long value;
        cin >> value;
        prefixSum[i] = prefixSum[i - 1] + value;
    }

    // Answer each query using the prefix sum identity:
    // sum(left..right) = prefixSum[right] - prefixSum[left - 1]
    while (numQueries--) {
        int left, right;
        cin >> left >> right;
        cout << prefixSum[right] - prefixSum[left - 1] << "\n";
    }

    return 0;
}
