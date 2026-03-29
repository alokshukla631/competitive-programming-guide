/*
 * Problem: Shortest Routes I
 * Link: https://cses.fi/problemset/task/1671
 *
 * Approach:
 * - Standard Dijkstra's algorithm from node 1 to all other nodes.
 * - Use priority queue (min-heap) with (distance, node) pairs.
 * - Skip outdated entries where d > dist[u].
 * - Graph is directed and weighted with non-negative weights.
 *
 * Time: O((N + M) log N)
 */

#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numNodes, numEdges;
    cin >> numNodes >> numEdges;

    vector<vector<pair<int, long long>>> adjacencyList(numNodes + 1);
    for (int i = 0; i < numEdges; i++) {
        int fromNode, toNode;
        long long weight;
        cin >> fromNode >> toNode >> weight;
        adjacencyList[fromNode].push_back({toNode, weight});
    }

    vector<long long> shortestDist(numNodes + 1, LLONG_MAX);

    // Min-heap ordered by distance: (distance, node)
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> minHeap;

    shortestDist[1] = 0;
    minHeap.push({0, 1});

    while (!minHeap.empty()) {
        auto [currentDist, currentNode] = minHeap.top();
        minHeap.pop();

        // Skip stale entries where we already found a better path
        if (currentDist > shortestDist[currentNode]) continue;

        // Try to relax all outgoing edges from currentNode
        for (auto [neighbor, edgeWeight] : adjacencyList[currentNode]) {
            if (shortestDist[currentNode] + edgeWeight < shortestDist[neighbor]) {
                shortestDist[neighbor] = shortestDist[currentNode] + edgeWeight;
                minHeap.push({shortestDist[neighbor], neighbor});
            }
        }
    }

    for (int i = 1; i <= numNodes; i++)
        cout << shortestDist[i] << " \n"[i == numNodes];

    return 0;
}
