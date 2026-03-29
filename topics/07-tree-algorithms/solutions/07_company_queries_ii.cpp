/*
 * CSES - Company Queries II
 * https://cses.fi/problemset/task/1688
 *
 * Approach:
 * Given a rooted tree, answer queries: "What is the lowest common ancestor
 * (LCA) of nodes a and b?"
 *
 * LCA via binary lifting:
 * 1. Precompute kthAncestor[v][j] (2^j-th ancestor) and depthOf[v] for all nodes.
 * 2. To find LCA(a, b):
 *    a) Bring a and b to the same depth by lifting the deeper one.
 *    b) If they're now equal, that's the LCA.
 *    c) Otherwise, lift both simultaneously from the highest power of 2
 *       downward: if kthAncestor[a][j] != kthAncestor[b][j], jump both up.
 *    d) After the loop, kthAncestor[a][0] is the LCA.
 *
 * Time: O(n log n) preprocessing, O(log n) per query.
 * Space: O(n log n)
 */

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int MAXN = 200005;
const int LOG = 18;

vector<int> childList[MAXN];
int kthAncestor[MAXN][LOG];
int depthOf[MAXN];
int numNodes, numQueries;

// BFS from the root to compute depth of every node
void computeDepths() {
    queue<int> bfsQueue;
    bfsQueue.push(1);
    depthOf[1] = 0;
    while (!bfsQueue.empty()) {
        int currentNode = bfsQueue.front();
        bfsQueue.pop();
        for (int child : childList[currentNode]) {
            depthOf[child] = depthOf[currentNode] + 1;
            bfsQueue.push(child);
        }
    }
}

// Find the lowest common ancestor of nodeA and nodeB using binary lifting
int findLCA(int nodeA, int nodeB) {
    // Step 1: bring both nodes to the same depth
    if (depthOf[nodeA] < depthOf[nodeB]) swap(nodeA, nodeB);

    int depthDiff = depthOf[nodeA] - depthOf[nodeB];
    for (int power = 0; power < LOG; power++) {
        if ((depthDiff >> power) & 1) {
            nodeA = kthAncestor[nodeA][power];
        }
    }

    // Step 2: if they meet, we found the LCA
    if (nodeA == nodeB) return nodeA;

    // Step 3: lift both nodes simultaneously until their ancestors diverge
    // After this loop, nodeA and nodeB will be direct children of the LCA
    for (int power = LOG - 1; power >= 0; power--) {
        if (kthAncestor[nodeA][power] != kthAncestor[nodeB][power]) {
            nodeA = kthAncestor[nodeA][power];
            nodeB = kthAncestor[nodeB][power];
        }
    }

    return kthAncestor[nodeA][0];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> numNodes >> numQueries;

    // Read parent of each node (node 1 is root with no parent)
    kthAncestor[1][0] = 0;
    for (int i = 2; i <= numNodes; i++) {
        cin >> kthAncestor[i][0];
        childList[kthAncestor[i][0]].push_back(i);
    }

    // Compute depths via BFS from root
    computeDepths();

    // Build binary lifting table: kthAncestor[node][power] = (2^power)-th ancestor
    for (int power = 1; power < LOG; power++) {
        for (int node = 1; node <= numNodes; node++) {
            kthAncestor[node][power] = kthAncestor[kthAncestor[node][power - 1]][power - 1];
        }
    }

    // Answer LCA queries
    while (numQueries--) {
        int nodeA, nodeB;
        cin >> nodeA >> nodeB;
        cout << findLCA(nodeA, nodeB) << "\n";
    }

    return 0;
}
