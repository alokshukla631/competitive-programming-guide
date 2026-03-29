/*
 * CSES - Dynamic Range Sum Queries
 * https://cses.fi/problemset/task/1648
 *
 * Approach: Fenwick Tree (Binary Indexed Tree)
 * Supports point updates and prefix sum queries in O(log n) each.
 * For a range sum query (left, right), compute prefixQuery(right) - prefixQuery(left - 1).
 * The key insight: index i is responsible for elements in the range
 * [i - (i & -i) + 1, i], where (i & -i) extracts the lowest set bit.
 */

#include <iostream>
#include <vector>

using namespace std;

// Fenwick tree stored as a 1-indexed array
vector<long long> fenwickTree;
int treeSize;

// Add delta to position index, propagating up the tree
void updateFenwick(int index, long long delta) {
    for (; index <= treeSize; index += index & (-index)) {
        fenwickTree[index] += delta;
    }
}

// Return the prefix sum from index 1 to index
long long queryFenwick(int index) {
    long long result = 0;
    for (; index > 0; index -= index & (-index)) {
        result += fenwickTree[index];
    }
    return result;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements, numQueries;
    cin >> numElements >> numQueries;

    treeSize = numElements;
    fenwickTree.assign(numElements + 1, 0);

    // Store original values to compute deltas for updates
    vector<long long> values(numElements + 1);
    for (int i = 1; i <= numElements; i++) {
        cin >> values[i];
        updateFenwick(i, values[i]);
    }

    while (numQueries--) {
        int queryType;
        cin >> queryType;

        if (queryType == 1) {
            // Point update: set position to new value
            int position;
            long long newValue;
            cin >> position >> newValue;

            // Compute the difference and apply it
            long long delta = newValue - values[position];
            values[position] = newValue;
            updateFenwick(position, delta);
        } else {
            // Range sum query: sum of elements in [left, right]
            int left, right;
            cin >> left >> right;
            cout << queryFenwick(right) - queryFenwick(left - 1) << "\n";
        }
    }

    return 0;
}
