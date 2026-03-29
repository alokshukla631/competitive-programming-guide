/*
 * Problem: Edit Distance
 * Source:  CSES - https://cses.fi/problemset/task/1639
 *
 * Task:    Find the minimum number of operations (insert, delete, replace)
 *          to transform string a into string b.
 *
 * Approach:
 *   Classic 2D DP on the two strings.
 *
 *   State:      minOps[i][j] = edit distance between first i chars of a
 *               and first j chars of b
 *   Transition: If a[i-1] == b[j-1]: minOps[i][j] = minOps[i-1][j-1]
 *               Else: minOps[i][j] = 1 + min(minOps[i-1][j-1],   // replace
 *                                             minOps[i-1][j],     // delete from a
 *                                             minOps[i][j-1])     // insert into a
 *   Base case:  minOps[i][0] = i, minOps[0][j] = j
 *
 * Time:  O(lenA * lenB)
 * Space: O(lenA * lenB)
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string source, target;
    cin >> source >> target;

    int lenA = source.size();
    int lenB = target.size();

    // minOps[i][j] = minimum edits to convert source[0..i-1] to target[0..j-1]
    vector<vector<int>> minOps(lenA + 1, vector<int>(lenB + 1, 0));

    // Base cases: transforming to/from empty string
    for (int i = 0; i <= lenA; i++) minOps[i][0] = i;
    for (int j = 0; j <= lenB; j++) minOps[0][j] = j;

    for (int i = 1; i <= lenA; i++) {
        for (int j = 1; j <= lenB; j++) {
            if (source[i - 1] == target[j - 1]) {
                // Characters match, no operation needed
                minOps[i][j] = minOps[i - 1][j - 1];
            } else {
                int replaceCost = minOps[i - 1][j - 1];
                int deleteCost  = minOps[i - 1][j];
                int insertCost  = minOps[i][j - 1];
                minOps[i][j] = 1 + min({replaceCost, deleteCost, insertCost});
            }
        }
    }

    cout << minOps[lenA][lenB] << "\n";
    return 0;
}
