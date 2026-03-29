/*
 * Problem: Road Reparation
 * Link: https://cses.fi/problemset/task/1675
 *
 * Approach:
 * - Find Minimum Spanning Tree using Kruskal's algorithm.
 * - Sort all edges by weight.
 * - Use Union-Find to add edges greedily (smallest first), skipping
 *   edges that would create a cycle.
 * - If we can't connect all nodes (fewer than N-1 edges used), print IMPOSSIBLE.
 *
 * Time: O(M log M)
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int parentOf[200005];
int componentSize[200005];

// Find root with path compression
int findRoot(int node) {
    if (parentOf[node] != node)
        parentOf[node] = findRoot(parentOf[node]);
    return parentOf[node];
}

// Union by size: attach smaller tree under larger tree's root
bool unionSets(int nodeA, int nodeB) {
    nodeA = findRoot(nodeA);
    nodeB = findRoot(nodeB);
    if (nodeA == nodeB) return false; // already in same component
    if (componentSize[nodeA] < componentSize[nodeB]) swap(nodeA, nodeB);
    parentOf[nodeB] = nodeA;
    componentSize[nodeA] += componentSize[nodeB];
    return true;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numNodes, numEdges;
    cin >> numNodes >> numEdges;

    struct Edge {
        int fromNode, toNode;
        long long weight;
        bool operator<(const Edge& other) const { return weight < other.weight; }
    };

    vector<Edge> edgeList(numEdges);
    for (int i = 0; i < numEdges; i++)
        cin >> edgeList[i].fromNode >> edgeList[i].toNode >> edgeList[i].weight;

    // Sort edges by weight for greedy selection
    sort(edgeList.begin(), edgeList.end());

    // Initialize each node as its own component
    for (int i = 1; i <= numNodes; i++) {
        parentOf[i] = i;
        componentSize[i] = 1;
    }

    long long totalCost = 0;
    int edgesUsed = 0;

    // Greedily pick smallest edges that connect different components
    for (auto& [fromNode, toNode, weight] : edgeList) {
        if (unionSets(fromNode, toNode)) {
            totalCost += weight;
            edgesUsed++;
            // MST is complete once we have N-1 edges
            if (edgesUsed == numNodes - 1) break;
        }
    }

    if (edgesUsed < numNodes - 1)
        cout << "IMPOSSIBLE\n";
    else
        cout << totalCost << "\n";

    return 0;
}
