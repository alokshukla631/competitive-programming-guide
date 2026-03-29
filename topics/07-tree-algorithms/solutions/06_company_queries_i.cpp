/*
 * CSES - Company Queries I
 * https://cses.fi/problemset/task/1687
 *
 * Approach:
 * Given a rooted tree (company hierarchy), answer queries of the form:
 * "What is the k-th ancestor of node x?" (or report -1 if it doesn't exist).
 *
 * Binary lifting:
 * - kthAncestor[x][j] = the (2^j)-th ancestor of x.
 * - kthAncestor[x][0] = parent[x].
 * - kthAncestor[x][j] = kthAncestor[kthAncestor[x][j-1]][j-1].
 *
 * To find the k-th ancestor, decompose k in binary and jump accordingly.
 *
 * Time: O(n log n) preprocessing, O(log n) per query.
 * Space: O(n log n)
 */

#include <iostream>

using namespace std;

const int MAXN = 200005;
const int LOG = 18; // 2^18 > 200000

int kthAncestor[MAXN][LOG];
int numNodes, numQueries;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> numNodes >> numQueries;

    // Node 1 is the root (no parent), represented by 0
    kthAncestor[1][0] = 0;
    for (int i = 2; i <= numNodes; i++) {
        cin >> kthAncestor[i][0];
    }

    // Build the binary lifting table: kthAncestor[node][power] stores
    // the (2^power)-th ancestor of node
    for (int power = 1; power < LOG; power++) {
        for (int node = 1; node <= numNodes; node++) {
            kthAncestor[node][power] = kthAncestor[kthAncestor[node][power - 1]][power - 1];
        }
    }

    // Answer each query by decomposing k into powers of 2
    while (numQueries--) {
        int targetNode, stepsUp;
        cin >> targetNode >> stepsUp;

        // Walk up the tree by jumping through set bits of stepsUp
        for (int power = 0; power < LOG; power++) {
            if (targetNode == 0) break;
            if (stepsUp & (1 << power)) {
                targetNode = kthAncestor[targetNode][power];
            }
        }

        cout << (targetNode == 0 ? -1 : targetNode) << "\n";
    }

    return 0;
}
