/*
 * Problem: Road Construction
 * Link: https://cses.fi/problemset/task/1676
 *
 * Approach:
 * - Use Union-Find (DSU) to process edges one by one.
 * - Track number of components and size of largest component.
 * - Initially: N components, largest size = 1.
 * - For each road: if it connects two different components, merge them,
 *   decrement component count, update max size.
 * - After each road, print current number of components and largest size.
 *
 * Time: O(M * alpha(N)) which is nearly O(M)
 */

#include <iostream>
#include <algorithm>

using namespace std;

int parentOf[200005];
int componentSize[200005];

// Find root with path compression
int findRoot(int node) {
    if (parentOf[node] != node)
        parentOf[node] = findRoot(parentOf[node]);
    return parentOf[node];
}

// Union by size: attach smaller tree under larger tree's root
bool unionSets(int nodeA, int nodeB) {
    nodeA = findRoot(nodeA);
    nodeB = findRoot(nodeB);
    if (nodeA == nodeB) return false; // already in same component
    if (componentSize[nodeA] < componentSize[nodeB]) swap(nodeA, nodeB);
    parentOf[nodeB] = nodeA;
    componentSize[nodeA] += componentSize[nodeB];
    return true;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numNodes, numEdges;
    cin >> numNodes >> numEdges;

    // Initialize each node as its own component of size 1
    for (int i = 1; i <= numNodes; i++) {
        parentOf[i] = i;
        componentSize[i] = 1;
    }

    int numComponents = numNodes;
    int largestComponent = 1;

    for (int i = 0; i < numEdges; i++) {
        int nodeA, nodeB;
        cin >> nodeA >> nodeB;

        if (unionSets(nodeA, nodeB)) {
            numComponents--;
            // After merging, check if the merged component is now the largest
            largestComponent = max(largestComponent, componentSize[findRoot(nodeA)]);
        }
        cout << numComponents << " " << largestComponent << "\n";
    }

    return 0;
}
