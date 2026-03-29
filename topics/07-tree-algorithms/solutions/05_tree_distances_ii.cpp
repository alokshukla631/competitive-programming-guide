/*
 * CSES - Tree Distances II
 * https://cses.fi/problemset/task/1133
 *
 * Approach:
 * For each node, compute the sum of distances to all other nodes.
 *
 * Rerooting DP:
 * 1. Root the tree at node 1. Compute subtreeSize[u] and
 *    subtreeDistSum[u] (sum of distances from u to all nodes in u's subtree).
 *    subtreeDistSum[u] = sum over children v of (subtreeDistSum[v] + subtreeSize[v]).
 *
 * 2. Now compute totalDistSum[u] = sum of distances from u to ALL nodes.
 *    For the root: totalDistSum[1] = subtreeDistSum[1].
 *    When we move from parent u to child v:
 *      - All subtreeSize[v] nodes in v's subtree get 1 closer.
 *      - All (n - subtreeSize[v]) nodes outside v's subtree get 1 farther.
 *      - totalDistSum[v] = totalDistSum[u] - subtreeSize[v] + (n - subtreeSize[v])
 *                        = totalDistSum[u] + n - 2 * subtreeSize[v]
 *
 * Time: O(n)
 * Space: O(n)
 */

#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 200005;
vector<int> childList[MAXN];
long long subtreeSize[MAXN], subtreeDistSum[MAXN], totalDistSum[MAXN];
int numNodes;

// First DFS (post-order): compute subtree sizes and within-subtree distance sums
void computeSubtreeInfo(int node, int parentNode) {
    subtreeSize[node] = 1;
    subtreeDistSum[node] = 0;
    for (int neighbor : childList[node]) {
        if (neighbor != parentNode) {
            computeSubtreeInfo(neighbor, node);
            subtreeSize[node] += subtreeSize[neighbor];
            // Each of the subtreeSize[neighbor] nodes in neighbor's subtree
            // contributes 1 extra to the distance from node (compared to from neighbor)
            subtreeDistSum[node] += subtreeDistSum[neighbor] + subtreeSize[neighbor];
        }
    }
}

// Second DFS (pre-order): reroot to compute total distance sums for all nodes
// When moving from parent to child, nodes in child's subtree get closer by 1,
// while all other nodes get farther by 1
void rerootDistances(int node, int parentNode) {
    for (int neighbor : childList[node]) {
        if (neighbor != parentNode) {
            totalDistSum[neighbor] = totalDistSum[node] + numNodes - 2 * subtreeSize[neighbor];
            rerootDistances(neighbor, node);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> numNodes;
    for (int i = 0; i < numNodes - 1; i++) {
        int nodeA, nodeB;
        cin >> nodeA >> nodeB;
        childList[nodeA].push_back(nodeB);
        childList[nodeB].push_back(nodeA);
    }

    // Phase 1: compute subtree info rooted at node 1
    computeSubtreeInfo(1, 0);

    // Phase 2: reroot DP to get total distance sums for every node
    totalDistSum[1] = subtreeDistSum[1];
    rerootDistances(1, 0);

    for (int i = 1; i <= numNodes; i++) {
        cout << totalDistSum[i];
        if (i < numNodes) cout << ' ';
    }
    cout << "\n";

    return 0;
}
