/*
 * CSES - Subordinates
 * https://cses.fi/problemset/task/1674
 *
 * Approach:
 * We are given a rooted tree where node 1 is the root. For each node,
 * we need to count the number of nodes in its subtree (excluding itself).
 *
 * This is a straightforward subtree size computation. Run a DFS from
 * the root, and for each node, its subtree size equals 1 (itself) plus
 * the sum of subtree sizes of all its children. The answer for each
 * node is subtreeSize[node] - 1 (excluding itself).
 *
 * Time: O(n)
 * Space: O(n)
 */

#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 200005;
vector<int> childList[MAXN];
int subtreeSize[MAXN];
int numNodes;

// Compute the subtree size for each node via post-order DFS
void computeSubtreeSize(int node) {
    subtreeSize[node] = 1;
    for (int child : childList[node]) {
        computeSubtreeSize(child);
        subtreeSize[node] += subtreeSize[child];
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> numNodes;
    for (int i = 2; i <= numNodes; i++) {
        int parentNode;
        cin >> parentNode;
        childList[parentNode].push_back(i);
    }

    computeSubtreeSize(1);

    // Output subordinate count (subtree size minus the node itself)
    for (int i = 1; i <= numNodes; i++) {
        cout << subtreeSize[i] - 1;
        if (i < numNodes) cout << ' ';
    }
    cout << "\n";

    return 0;
}
