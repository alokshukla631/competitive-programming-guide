/*
 * CSES - Tree Matching
 * https://cses.fi/problemset/task/1130
 *
 * Approach:
 * Find the maximum matching in a tree (maximum number of edges such that
 * no two share an endpoint).
 *
 * Use a greedy/DP approach with DFS from the root. For each node u, after
 * processing all children, if any child v is unmatched, we can match the
 * edge (u, v) and increment the answer. We greedily match u with one
 * unmatched child (if any exist).
 *
 * isMatched[u] = 0 means u is unmatched, isMatched[u] = 1 means u is matched.
 * Process in postorder: for each node, try to match it with an unmatched child.
 *
 * Time: O(n)
 * Space: O(n)
 */

#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 200005;
vector<int> childList[MAXN];
int isMatched[MAXN];
int matchingSize = 0;
int numNodes;

// Greedy DFS: after visiting all children, try to match this node
// with one of its unmatched children
void findMatching(int node, int parentNode) {
    for (int neighbor : childList[node]) {
        if (neighbor != parentNode) {
            findMatching(neighbor, node);
        }
    }

    // After processing all children, greedily match with an unmatched child
    for (int neighbor : childList[node]) {
        if (neighbor != parentNode && !isMatched[neighbor]) {
            // Match the edge (node, neighbor)
            isMatched[node] = 1;
            isMatched[neighbor] = 1;
            matchingSize++;
            break; // each node can only be matched once
        }
    }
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

    findMatching(1, 0);

    cout << matchingSize << "\n";

    return 0;
}
