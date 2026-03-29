/*
 * Problem: Message Route
 * Link: https://cses.fi/problemset/task/1667
 *
 * Approach:
 * - Standard BFS shortest path from node 1 to node N.
 * - Track parent of each node to reconstruct the path.
 * - BFS guarantees shortest path since all edges are unweighted.
 *
 * Time: O(N + M)
 */

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numNodes, numEdges;
    cin >> numNodes >> numEdges;

    vector<vector<int>> adjacencyList(numNodes + 1);
    for (int i = 0; i < numEdges; i++) {
        int nodeA, nodeB;
        cin >> nodeA >> nodeB;
        adjacencyList[nodeA].push_back(nodeB);
        adjacencyList[nodeB].push_back(nodeA);
    }

    vector<int> shortestDist(numNodes + 1, -1);
    vector<int> parentNode(numNodes + 1, -1);
    queue<int> bfsQueue;

    // Start BFS from node 1
    shortestDist[1] = 0;
    bfsQueue.push(1);

    while (!bfsQueue.empty()) {
        int currentNode = bfsQueue.front();
        bfsQueue.pop();
        // Explore all neighbors of the current node
        for (int neighbor : adjacencyList[currentNode]) {
            if (shortestDist[neighbor] == -1) {
                shortestDist[neighbor] = shortestDist[currentNode] + 1;
                parentNode[neighbor] = currentNode;
                bfsQueue.push(neighbor);
            }
        }
    }

    if (shortestDist[numNodes] == -1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    // Reconstruct path by following parent pointers from destination to source
    vector<int> path;
    for (int node = numNodes; node != -1; node = parentNode[node])
        path.push_back(node);
    reverse(path.begin(), path.end());

    cout << path.size() << "\n";
    for (int node : path)
        cout << node << " ";
    cout << "\n";

    return 0;
}
