/*
 * Problem: Cycle Finding
 * Link: https://cses.fi/problemset/task/1197
 *
 * Approach:
 * - Use Bellman-Ford to detect a negative cycle in a directed weighted graph.
 * - Run N rounds of relaxation (instead of the usual N-1).
 * - If any edge can still be relaxed on the Nth round, there's a negative cycle.
 * - To find the actual cycle:
 *   1. Track the node that was relaxed on the Nth iteration.
 *   2. Follow parent pointers back N times to ensure we're inside the cycle.
 *   3. Then follow parent pointers until we return to the same node.
 * - Initialize dist to 0 for all nodes (we want to find ANY negative cycle,
 *   not just one reachable from a specific source).
 *
 * Time: O(N * M)
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numNodes, numEdges;
    cin >> numNodes >> numEdges;

    struct Edge {
        int fromNode, toNode;
        long long weight;
    };

    vector<Edge> edgeList(numEdges);
    for (int i = 0; i < numEdges; i++)
        cin >> edgeList[i].fromNode >> edgeList[i].toNode >> edgeList[i].weight;

    vector<long long> shortestDist(numNodes + 1, 0);
    vector<int> parentNode(numNodes + 1, -1);
    int lastRelaxedNode = -1;

    // Run N rounds of Bellman-Ford relaxation
    for (int round = 0; round < numNodes; round++) {
        lastRelaxedNode = -1;
        for (auto& [fromNode, toNode, weight] : edgeList) {
            // Try to relax this edge
            if (shortestDist[fromNode] + weight < shortestDist[toNode]) {
                shortestDist[toNode] = shortestDist[fromNode] + weight;
                parentNode[toNode] = fromNode;
                lastRelaxedNode = toNode;
            }
        }
    }

    if (lastRelaxedNode == -1) {
        // No edge was relaxed in the Nth round -- no negative cycle exists
        cout << "NO\n";
        return 0;
    }

    cout << "YES\n";

    // Go back N steps along parent pointers to guarantee we land inside the cycle
    int cycleNode = lastRelaxedNode;
    for (int i = 0; i < numNodes; i++)
        cycleNode = parentNode[cycleNode];

    // Trace the cycle starting from cycleNode until we loop back to it
    vector<int> cyclePath;
    int currentNode = cycleNode;
    do {
        cyclePath.push_back(currentNode);
        currentNode = parentNode[currentNode];
    } while (currentNode != cycleNode);
    cyclePath.push_back(cycleNode);

    reverse(cyclePath.begin(), cyclePath.end());

    for (int node : cyclePath)
        cout << node << " ";
    cout << "\n";

    return 0;
}
