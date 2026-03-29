/*
 * CSES - Tree Distances I
 * https://cses.fi/problemset/task/1132
 *
 * Approach:
 * For each node, find the maximum distance to any other node.
 *
 * Key insight: The farthest node from any node u is always one of the
 * two endpoints of the tree's diameter. So:
 * 1. Find one diameter endpoint 'a' using BFS from node 1.
 * 2. Find the other diameter endpoint 'b' using BFS from 'a'.
 *    Store distances from 'a' in distFromA[].
 * 3. BFS from 'b'. Store distances from 'b' in distFromB[].
 * 4. For each node u, answer = max(distFromA[u], distFromB[u]).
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
int distFromA[MAXN], distFromB[MAXN];
int numNodes;

// BFS from sourceNode, fills the provided distance array,
// and returns the node farthest from sourceNode
int bfsFarthest(int sourceNode, int* distArray) {
    fill(distArray, distArray + numNodes + 1, -1);
    queue<int> bfsQueue;
    bfsQueue.push(sourceNode);
    distArray[sourceNode] = 0;
    int farthestNode = sourceNode;

    while (!bfsQueue.empty()) {
        int currentNode = bfsQueue.front();
        bfsQueue.pop();
        for (int neighbor : childList[currentNode]) {
            if (distArray[neighbor] == -1) {
                distArray[neighbor] = distArray[currentNode] + 1;
                bfsQueue.push(neighbor);
                if (distArray[neighbor] > distArray[farthestNode]) {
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

    // Find the two endpoints of the diameter via two BFS passes
    int endpointA = bfsFarthest(1, distFromA);
    int endpointB = bfsFarthest(endpointA, distFromA);
    bfsFarthest(endpointB, distFromB);

    // The farthest distance from any node is the max of its distances
    // to the two diameter endpoints
    for (int i = 1; i <= numNodes; i++) {
        cout << max(distFromA[i], distFromB[i]);
        if (i < numNodes) cout << ' ';
    }
    cout << "\n";

    return 0;
}
