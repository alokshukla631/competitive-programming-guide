/*
 * Problem: Longest Flight Route
 * Link: https://cses.fi/problemset/task/1680
 *
 * Approach:
 * - DP on DAG: find the longest path from node 1 to node N.
 * - First, get topological order using Kahn's algorithm.
 * - Then, process nodes in topological order.
 * - dp[v] = maximum number of nodes on a path from 1 to v.
 * - For each node u in topo order, update dp[v] = max(dp[v], dp[u] + 1)
 *   for all neighbors v of u.
 * - Track parent for path reconstruction.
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
    vector<int> inDegree(numNodes + 1, 0);

    for (int i = 0; i < numEdges; i++) {
        int fromNode, toNode;
        cin >> fromNode >> toNode;
        adjacencyList[fromNode].push_back(toNode);
        inDegree[toNode]++;
    }

    // Kahn's algorithm to compute topological order
    queue<int> readyQueue;
    for (int i = 1; i <= numNodes; i++)
        if (inDegree[i] == 0)
            readyQueue.push(i);

    vector<int> topologicalOrder;
    while (!readyQueue.empty()) {
        int currentNode = readyQueue.front();
        readyQueue.pop();
        topologicalOrder.push_back(currentNode);
        for (int neighbor : adjacencyList[currentNode])
            if (--inDegree[neighbor] == 0)
                readyQueue.push(neighbor);
    }

    // DP along topological order to find longest path from node 1
    vector<int> longestPath(numNodes + 1, -1);
    vector<int> parentNode(numNodes + 1, -1);
    longestPath[1] = 1; // path of length 1 (just node 1 itself)

    for (int currentNode : topologicalOrder) {
        if (longestPath[currentNode] == -1) continue; // not reachable from node 1

        // Try extending the path through each outgoing edge
        for (int neighbor : adjacencyList[currentNode]) {
            if (longestPath[currentNode] + 1 > longestPath[neighbor]) {
                longestPath[neighbor] = longestPath[currentNode] + 1;
                parentNode[neighbor] = currentNode;
            }
        }
    }

    if (longestPath[numNodes] == -1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    // Reconstruct path by tracing parent pointers from destination to source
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
