/*
 * Problem: Building Teams
 * Link: https://cses.fi/problemset/task/1668
 *
 * Approach:
 * - This is a bipartite check. We need to assign each person to team 1 or 2
 *   such that no two friends are on the same team.
 * - Use BFS coloring: assign colors 1 and 2 alternately.
 * - If we find two adjacent nodes with the same color, it's IMPOSSIBLE.
 * - Must handle disconnected components.
 *
 * Time: O(N + M)
 */

#include <iostream>
#include <vector>
#include <queue>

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

    // teamColor[i] = 0 means uncolored, 1 or 2 means assigned team
    vector<int> teamColor(numNodes + 1, 0);

    for (int i = 1; i <= numNodes; i++) {
        if (teamColor[i] != 0) continue;

        // BFS to assign alternating colors within this component
        queue<int> bfsQueue;
        bfsQueue.push(i);
        teamColor[i] = 1;

        while (!bfsQueue.empty()) {
            int currentNode = bfsQueue.front();
            bfsQueue.pop();
            for (int neighbor : adjacencyList[currentNode]) {
                if (teamColor[neighbor] == 0) {
                    // Assign opposite color: 1->2 or 2->1
                    teamColor[neighbor] = 3 - teamColor[currentNode];
                    bfsQueue.push(neighbor);
                } else if (teamColor[neighbor] == teamColor[currentNode]) {
                    // Two adjacent nodes share the same color -- not bipartite
                    cout << "IMPOSSIBLE\n";
                    return 0;
                }
            }
        }
    }

    for (int i = 1; i <= numNodes; i++)
        cout << teamColor[i] << " \n"[i == numNodes];

    return 0;
}
