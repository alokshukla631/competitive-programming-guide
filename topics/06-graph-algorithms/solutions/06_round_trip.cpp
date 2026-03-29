/*
 * Problem: Round Trip
 * Link: https://cses.fi/problemset/task/1669
 *
 * Approach:
 * - Find a cycle in an undirected graph using DFS.
 * - During DFS, if we visit a node that's already in the current DFS stack
 *   (and it's not our direct parent), we found a cycle.
 * - Track parents to reconstruct the cycle.
 * - We use iterative-style tracking with parent array and DFS states.
 *
 * Time: O(N + M)
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int numNodes, numEdges;
vector<int> adjacencyList[200005];
int parentNode[200005];
int dfsState[200005]; // 0=unvisited, 1=in progress, 2=finished

int cycleStart = -1, cycleEnd = -1;

bool dfs(int currentNode, int cameFrom) {
    dfsState[currentNode] = 1; // mark as in progress
    parentNode[currentNode] = cameFrom;

    for (int neighbor : adjacencyList[currentNode]) {
        if (neighbor == cameFrom) {
            // Skip the edge we came from (only once, to handle multi-edges)
            cameFrom = -1;
            continue;
        }
        if (dfsState[neighbor] == 1) {
            // Found a back edge to a node still in the DFS stack -- cycle detected
            cycleStart = neighbor;
            cycleEnd = currentNode;
            return true;
        }
        if (dfsState[neighbor] == 0) {
            if (dfs(neighbor, currentNode)) return true;
        }
    }

    dfsState[currentNode] = 2; // mark as finished
    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> numNodes >> numEdges;
    for (int i = 0; i < numEdges; i++) {
        int nodeA, nodeB;
        cin >> nodeA >> nodeB;
        adjacencyList[nodeA].push_back(nodeB);
        adjacencyList[nodeB].push_back(nodeA);
    }

    // Try DFS from each unvisited node to find a cycle
    for (int i = 1; i <= numNodes; i++) {
        if (dfsState[i] == 0) {
            if (dfs(i, -1)) break;
        }
    }

    if (cycleStart == -1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    // Reconstruct cycle by following parent pointers from cycleEnd back to cycleStart
    vector<int> cyclePath;
    cyclePath.push_back(cycleStart);
    for (int node = cycleEnd; node != cycleStart; node = parentNode[node])
        cyclePath.push_back(node);
    cyclePath.push_back(cycleStart);
    reverse(cyclePath.begin(), cyclePath.end());

    cout << cyclePath.size() << "\n";
    for (int node : cyclePath)
        cout << node << " ";
    cout << "\n";

    return 0;
}
