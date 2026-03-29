/*
 * Problem: Kefa and Park
 * Link: https://codeforces.com/problemset/problem/580/C
 *
 * Approach:
 * - Tree rooted at node 1. Each node has a cat (1) or not (0).
 * - Find number of leaves reachable from root such that on the path from
 *   root to leaf, the maximum number of consecutive cats is <= m.
 * - DFS from root, tracking current consecutive cat count.
 * - When we reach a cat node, increment consecutive count.
 * - When we reach a non-cat node, reset consecutive count to 0.
 * - If consecutive count exceeds m, stop exploring that branch.
 * - Count leaves that we reach without exceeding the limit.
 *
 * Time: O(N)
 */

#include <iostream>
#include <vector>

using namespace std;

int numNodes, maxConsecutiveCats;
vector<int> adjacencyList[200005];
int hasCat[200005];
int validLeafCount = 0;

void dfs(int currentNode, int parentNode, int consecutiveCats) {
    // Update consecutive cat count based on current node
    if (hasCat[currentNode])
        consecutiveCats++;
    else
        consecutiveCats = 0;

    // Prune: too many consecutive cats on this path
    if (consecutiveCats > maxConsecutiveCats) return;

    // Check if this node is a leaf (no children other than parent)
    bool isLeaf = true;
    for (int neighbor : adjacencyList[currentNode]) {
        if (neighbor != parentNode) {
            isLeaf = false;
            dfs(neighbor, currentNode, consecutiveCats);
        }
    }

    // If this is a leaf and we haven't exceeded the cat limit, count it
    if (isLeaf)
        validLeafCount++;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> numNodes >> maxConsecutiveCats;
    for (int i = 1; i <= numNodes; i++)
        cin >> hasCat[i];

    for (int i = 0; i < numNodes - 1; i++) {
        int nodeA, nodeB;
        cin >> nodeA >> nodeB;
        adjacencyList[nodeA].push_back(nodeB);
        adjacencyList[nodeB].push_back(nodeA);
    }

    dfs(1, -1, 0);
    cout << validLeafCount << "\n";

    return 0;
}
