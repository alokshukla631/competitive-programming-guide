/*
 * CSES - List Removals
 * https://cses.fi/problemset/task/1749
 *
 * Approach: Segment Tree for k-th element queries
 * Maintain a segment tree where each leaf stores 1 (element present) or 0 (removed).
 * Each internal node stores the count of remaining elements in its range.
 * To find and remove the k-th remaining element, walk down the tree:
 *   - If the left child's count >= k, the answer is in the left subtree
 *   - Otherwise, subtract the left count and recurse into the right subtree
 * After finding the leaf, set it to 0 and update ancestors.
 * O(n log n) total time.
 */

#include <iostream>
#include <vector>

using namespace std;

vector<int> segTree;  // stores count of remaining elements in each range
int segSize;          // number of leaves (power of 2)

// Build the tree bottom-up: each internal node = sum of children
void buildSegTree() {
    for (int i = segSize - 1; i >= 1; i--) {
        segTree[i] = segTree[2 * i] + segTree[2 * i + 1];
    }
}

// Find the k-th remaining element (1-indexed), remove it, and return its leaf index
// Walks from the root down to the leaf
int findAndRemove(int kthPosition) {
    int node = 1;

    // Traverse from root to leaf
    while (node < segSize) {
        int leftChild = 2 * node;
        int rightChild = 2 * node + 1;

        if (segTree[leftChild] >= kthPosition) {
            // The k-th element is in the left subtree
            node = leftChild;
        } else {
            // Subtract the left subtree count and go right
            kthPosition -= segTree[leftChild];
            node = rightChild;
        }
    }

    // node is now a leaf; mark it as removed
    segTree[node] = 0;

    // The 1-indexed position of this element is (node - segSize + 1)
    int elementIndex = node - segSize + 1;

    // Update all ancestors
    node /= 2;
    while (node >= 1) {
        segTree[node] = segTree[2 * node] + segTree[2 * node + 1];
        node /= 2;
    }

    return elementIndex;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements;
    cin >> numElements;

    // Store the original values
    vector<int> values(numElements + 1);
    for (int i = 1; i <= numElements; i++) {
        cin >> values[i];
    }

    // Initialize segment tree: each of the first numElements leaves is 1 (present)
    segSize = 1;
    while (segSize < numElements) {
        segSize *= 2;
    }

    segTree.assign(2 * segSize, 0);
    for (int i = 1; i <= numElements; i++) {
        segTree[i + segSize - 1] = 1;
    }
    buildSegTree();

    // Process each removal: find the k-th remaining element, print it, remove it
    for (int i = 0; i < numElements; i++) {
        int kthPosition;
        cin >> kthPosition;

        int removedIndex = findAndRemove(kthPosition);
        cout << values[removedIndex];

        if (i < numElements - 1) {
            cout << " ";
        }
    }
    cout << "\n";

    return 0;
}
