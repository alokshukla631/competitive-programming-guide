/*
 * CSES - Range Update Queries
 * https://cses.fi/problemset/task/1651
 *
 * Approach: Fenwick Tree with range update and point query
 * To add a value to all elements in [left, right], we use a difference array
 * technique on a Fenwick tree: add +delta at position left and -delta at
 * position right+1. A point query at position p is then the prefix sum
 * from 1 to p, which accumulates all updates that affect position p.
 * O(log n) per update, O(log n) per query.
 */

#include <iostream>
#include <vector>

using namespace std;

// Fenwick tree for the difference array
vector<long long> fenwickTree;
int treeSize;

// Add delta at position index (propagate up the tree)
void updateFenwick(int index, long long delta) {
    for (; index <= treeSize; index += index & (-index)) {
        fenwickTree[index] += delta;
    }
}

// Prefix sum query: returns sum from index 1 to index
// This gives the cumulative effect of all range updates on this position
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
    fenwickTree.assign(numElements + 2, 0); // +2 to safely update at right+1

    // Read values and insert them as difference array into the Fenwick tree
    // Original value at position i contributes: +values[i] at i, -values[i] at i+1
    vector<long long> values(numElements + 1);
    for (int i = 1; i <= numElements; i++) {
        cin >> values[i];
    }

    // Build the Fenwick tree from the difference array of the initial values
    // diff[1] = values[1], diff[i] = values[i] - values[i-1] for i > 1
    for (int i = 1; i <= numElements; i++) {
        long long diff = values[i] - (i > 1 ? values[i - 1] : 0);
        updateFenwick(i, diff);
    }

    while (numQueries--) {
        int queryType;
        cin >> queryType;

        if (queryType == 1) {
            // Range update: add delta to all elements in [left, right]
            int left, right;
            long long delta;
            cin >> left >> right >> delta;

            // Difference array trick: +delta at left, -delta at right+1
            updateFenwick(left, delta);
            if (right + 1 <= treeSize) {
                updateFenwick(right + 1, -delta);
            }
        } else {
            // Point query: get the current value at position
            int position;
            cin >> position;
            cout << queryFenwick(position) << "\n";
        }
    }

    return 0;
}
