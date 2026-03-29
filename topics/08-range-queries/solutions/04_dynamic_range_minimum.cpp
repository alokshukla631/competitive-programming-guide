/*
 * CSES - Dynamic Range Minimum Queries
 * https://cses.fi/problemset/task/1649
 *
 * Approach: Segment Tree
 * A complete binary tree where each node stores the minimum of its range.
 * Leaves correspond to individual elements. Internal nodes store the minimum
 * of their two children. Point updates and range minimum queries both run
 * in O(log n) by traversing a root-to-leaf path.
 *
 * We use a 1-indexed array of size 2*n. Leaves are at positions [n, 2n-1],
 * and internal node i has children 2i and 2i+1.
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

vector<int> segTree;
int segSize; // number of leaves (rounded up to next power of 2)

// Build the tree bottom-up: each internal node = min of its two children
void buildSegTree(int numElements) {
    for (int i = segSize - 1; i >= 1; i--) {
        segTree[i] = min(segTree[2 * i], segTree[2 * i + 1]);
    }
}

// Set the value at position pos (1-indexed) and update ancestors
void updateSegTree(int position, int newValue) {
    // Map to leaf index in the segment tree array
    int treeIndex = position + segSize - 1;
    segTree[treeIndex] = newValue;

    // Walk up to the root, updating each ancestor
    treeIndex /= 2;
    while (treeIndex >= 1) {
        segTree[treeIndex] = min(segTree[2 * treeIndex], segTree[2 * treeIndex + 1]);
        treeIndex /= 2;
    }
}

// Query the minimum value in the range [left, right] (1-indexed)
// Convert to 0-indexed leaf positions in the tree, then use iterative approach
int querySegTree(int left, int right) {
    int result = INT_MAX;

    // Convert to tree-array indices
    left += segSize - 1;
    right += segSize - 1;

    // Process the range from both ends, narrowing toward the middle
    while (left <= right) {
        // If left is a right child, it's not fully inside the parent's range
        if (left % 2 == 1) {
            result = min(result, segTree[left]);
            left++;
        }
        // If right is a left child, it's not fully inside the parent's range
        if (right % 2 == 0) {
            result = min(result, segTree[right]);
            right--;
        }
        left /= 2;
        right /= 2;
    }

    return result;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements, numQueries;
    cin >> numElements >> numQueries;

    // Find the smallest power of 2 >= numElements for the segment tree size
    segSize = 1;
    while (segSize < numElements) {
        segSize *= 2;
    }

    // Initialize all positions to INT_MAX (identity for min)
    segTree.assign(2 * segSize, INT_MAX);

    // Read values into the leaf positions
    for (int i = 1; i <= numElements; i++) {
        cin >> segTree[i + segSize - 1];
    }

    // Build internal nodes from leaves
    buildSegTree(numElements);

    while (numQueries--) {
        int queryType;
        cin >> queryType;

        if (queryType == 1) {
            // Point update: set element at position to newValue
            int position, newValue;
            cin >> position >> newValue;
            updateSegTree(position, newValue);
        } else {
            // Range minimum query over [left, right]
            int left, right;
            cin >> left >> right;
            cout << querySegTree(left, right) << "\n";
        }
    }

    return 0;
}
