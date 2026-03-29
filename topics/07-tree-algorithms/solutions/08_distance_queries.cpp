/*
 * CSES - Distance Queries
 * https://cses.fi/problemset/task/1135
 *
 * Approach:
 * Given an unrooted tree, answer queries: "What is the distance between
 * nodes a and b?"
 *
 * dist(a, b) = depthOf[a] + depthOf[b] - 2 * depthOf[LCA(a, b)]
 *
 * We root the tree at node 1, compute depths, build a binary lifting
 * table for LCA, and answer each query using the formula above.
 *
 * Time: O(n log n) preprocessing, O(log n) per query.
 * Space: O(n log n)
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 200005;
const int LOG = 18;

vector<int> childList[MAXN];
int kthAncestor[MAXN][LOG];
int depthOf[MAXN];
int numNodes, numQueries;

// DFS to compute depth and direct parent (kthAncestor[node][0]) for every node
void computeDepthsAndParents(int node, int parentNode, int currentDepth) {
    depthOf[node] = currentDepth;
    kthAncestor[node][0] = parentNode;
    for (int neighbor : childList[node]) {
        if (neighbor != parentNode) {
            computeDepthsAndParents(neighbor, node, currentDepth + 1);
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

    for (int i = 0; i < numNodes - 1; i++) {
        int nodeA, nodeB;
        cin >> nodeA >> nodeB;
        childList[nodeA].push_back(nodeB);
        childList[nodeB].push_back(nodeA);
    }

    // Root the tree at node 1 and compute depths + parents
    computeDepthsAndParents(1, 0, 0);

    // Build binary lifting table: kthAncestor[node][power] = (2^power)-th ancestor
    for (int power = 1; power < LOG; power++) {
        for (int node = 1; node <= numNodes; node++) {
            kthAncestor[node][power] = kthAncestor[kthAncestor[node][power - 1]][power - 1];
        }
    }

    // Answer distance queries using: dist(a,b) = depth[a] + depth[b] - 2*depth[LCA(a,b)]
    while (numQueries--) {
        int nodeA, nodeB;
        cin >> nodeA >> nodeB;
        int lcaNode = findLCA(nodeA, nodeB);
        cout << depthOf[nodeA] + depthOf[nodeB] - 2 * depthOf[lcaNode] << "\n";
    }

    return 0;
}
