/*
 * Problem: Flight Discount
 * Link: https://cses.fi/problemset/task/1195
 *
 * Approach:
 * - Modified Dijkstra with an extra state: whether we've used the discount.
 * - State: (node, usedDiscount) where usedDiscount is 0 or 1.
 * - dist[v][0] = shortest to v without using discount yet
 * - dist[v][1] = shortest to v having used discount on some edge
 * - From state (u, 0): go to (v, 0) with cost w, or (v, 1) with cost w/2
 * - From state (u, 1): go to (v, 1) with cost w (discount already used)
 * - Answer: min(dist[n][0], dist[n][1])
 *
 * Time: O((N + M) log N)
 */

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <array>
#include <tuple>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numNodes, numEdges;
    cin >> numNodes >> numEdges;

    vector<vector<pair<int, long long>>> adjacencyList(numNodes + 1);
    for (int i = 0; i < numEdges; i++) {
        int fromNode, toNode;
        long long flightCost;
        cin >> fromNode >> toNode >> flightCost;
        adjacencyList[fromNode].push_back({toNode, flightCost});
    }

    // shortestDist[node][usedDiscount]: minimum cost to reach node with given discount state
    vector<array<long long, 2>> shortestDist(numNodes + 1, {LLONG_MAX, LLONG_MAX});

    // Min-heap: (distance, node, usedDiscount)
    priority_queue<tuple<long long, int, int>,
                   vector<tuple<long long, int, int>>,
                   greater<>> minHeap;

    shortestDist[1][0] = 0;
    minHeap.push({0, 1, 0});

    while (!minHeap.empty()) {
        auto [currentDist, currentNode, usedDiscount] = minHeap.top();
        minHeap.pop();

        // Skip stale entries
        if (currentDist > shortestDist[currentNode][usedDiscount]) continue;

        for (auto [neighbor, edgeCost] : adjacencyList[currentNode]) {
            // Option 1: traverse this edge without using the discount
            if (shortestDist[currentNode][usedDiscount] + edgeCost < shortestDist[neighbor][usedDiscount]) {
                shortestDist[neighbor][usedDiscount] = shortestDist[currentNode][usedDiscount] + edgeCost;
                minHeap.push({shortestDist[neighbor][usedDiscount], neighbor, usedDiscount});
            }
            // Option 2: use the discount on this edge (only if not yet used)
            if (usedDiscount == 0) {
                long long discountedCost = shortestDist[currentNode][0] + edgeCost / 2;
                if (discountedCost < shortestDist[neighbor][1]) {
                    shortestDist[neighbor][1] = discountedCost;
                    minHeap.push({shortestDist[neighbor][1], neighbor, 1});
                }
            }
        }
    }

    cout << min(shortestDist[numNodes][0], shortestDist[numNodes][1]) << "\n";

    return 0;
}
