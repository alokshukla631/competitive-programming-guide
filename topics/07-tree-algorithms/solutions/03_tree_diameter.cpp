/*
 * CSES - Tree Diameter
 * https://cses.fi/problemset/task/1131
 *
 * Approach:
 * The diameter of a tree is the longest path between any two nodes.
 * Classic two-BFS algorithm:
 * 1. BFS from any node (say node 1), find the farthest node 'a'.
 * 2. BFS from 'a', find the farthest node 'b'.
 * 3. The distance from 'a' to 'b' is the diameter.
 *
 * This works because an endpoint of any diameter is always the farthest
 * node from any starting node.
 *
 * Time: O(n)
 * Space: O(n)
 */

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int MAXN = 200005;
vector<int> childList[MAXN];
int distFromSource[MAXN];
int numNodes;

// BFS from sourceNode, filling distFromSource[] and returning the farthest node
int bfsFarthest(int sourceNode) {
    fill(distFromSource, distFromSource + numNodes + 1, -1);
    queue<int> bfsQueue;
    bfsQueue.push(sourceNode);
    distFromSource[sourceNode] = 0;
    int farthestNode = sourceNode;

    while (!bfsQueue.empty()) {
        int currentNode = bfsQueue.front();
        bfsQueue.pop();
        for (int neighbor : childList[currentNode]) {
            if (distFromSource[neighbor] == -1) {
                distFromSource[neighbor] = distFromSource[currentNode] + 1;
                bfsQueue.push(neighbor);
                if (distFromSource[neighbor] > distFromSource[farthestNode]) {
                    farthestNode = neighbor;
                }
            }
        }
    }

    return farthestNode;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> numNodes;
    for (int i = 0; i < numNodes - 1; i++) {
        int nodeA, nodeB;
        cin >> nodeA >> nodeB;
        childList[nodeA].push_back(nodeB);
        childList[nodeB].push_back(nodeA);
    }

    // First BFS: find one endpoint of the diameter
    int endpointA = bfsFarthest(1);
    // Second BFS: find the other endpoint of the diameter
    int endpointB = bfsFarthest(endpointA);

    cout << distFromSource[endpointB] << "\n";

    return 0;
}
