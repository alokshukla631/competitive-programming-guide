/*
 * Problem: Shortest Routes II
 * Link: https://cses.fi/problemset/task/1672
 *
 * Approach:
 * - All-pairs shortest paths with Floyd-Warshall.
 * - N <= 500, so O(N^3) is fine.
 * - Initialize dist[i][j] = INF, dist[i][i] = 0, read edges.
 * - Triple loop: for each intermediate node k, try to improve dist[i][j]
 *   through k.
 * - Handle multiple edges between same pair by taking minimum.
 *
 * Time: O(N^3)
 */

#include <iostream>
#include <algorithm>

using namespace std;

long long shortestDist[505][505];
const long long INF = 1e18;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numNodes, numEdges, numQueries;
    cin >> numNodes >> numEdges >> numQueries;

    // Initialize distance matrix: 0 for self-loops, INF for everything else
    for (int i = 1; i <= numNodes; i++)
        for (int j = 1; j <= numNodes; j++)
            shortestDist[i][j] = (i == j) ? 0 : INF;

    for (int i = 0; i < numEdges; i++) {
        int nodeA, nodeB;
        long long weight;
        cin >> nodeA >> nodeB >> weight;
        // Take minimum in case of multiple edges between same pair
        shortestDist[nodeA][nodeB] = min(shortestDist[nodeA][nodeB], weight);
        shortestDist[nodeB][nodeA] = min(shortestDist[nodeB][nodeA], weight);
    }

    // Floyd-Warshall: intermediate node k must be the outermost loop.
    // For each pair (i, j), check if going through k gives a shorter path.
    for (int intermediateNode = 1; intermediateNode <= numNodes; intermediateNode++)
        for (int sourceNode = 1; sourceNode <= numNodes; sourceNode++)
            for (int destNode = 1; destNode <= numNodes; destNode++)
                if (shortestDist[sourceNode][intermediateNode] < INF && shortestDist[intermediateNode][destNode] < INF)
                    shortestDist[sourceNode][destNode] = min(shortestDist[sourceNode][destNode],
                        shortestDist[sourceNode][intermediateNode] + shortestDist[intermediateNode][destNode]);

    // Answer each query
    while (numQueries--) {
        int querySource, queryDest;
        cin >> querySource >> queryDest;
        cout << (shortestDist[querySource][queryDest] >= INF ? -1 : shortestDist[querySource][queryDest]) << "\n";
    }

    return 0;
}
