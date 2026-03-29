/*
 * Problem: Building Roads
 * Link: https://cses.fi/problemset/task/1666
 *
 * Approach:
 * - Find all connected components using BFS/DFS.
 * - To connect C components, we need exactly C-1 roads.
 * - Connect the first node of each component to the first node of the next.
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

    vector<bool> isVisited(numNodes + 1, false);
    vector<int> componentRoots;

    for (int i = 1; i <= numNodes; i++) {
        if (isVisited[i]) continue;

        // This node starts a new connected component
        componentRoots.push_back(i);

        // BFS to mark all nodes in this component as visited
        queue<int> bfsQueue;
        bfsQueue.push(i);
        isVisited[i] = true;
        while (!bfsQueue.empty()) {
            int currentNode = bfsQueue.front();
            bfsQueue.pop();
            for (int neighbor : adjacencyList[currentNode]) {
                if (!isVisited[neighbor]) {
                    isVisited[neighbor] = true;
                    bfsQueue.push(neighbor);
                }
            }
        }
    }

    // We need (number of components - 1) roads to connect everything
    cout << (int)componentRoots.size() - 1 << "\n";
    for (int i = 1; i < (int)componentRoots.size(); i++) {
        cout << componentRoots[0] << " " << componentRoots[i] << "\n";
    }

    return 0;
}
