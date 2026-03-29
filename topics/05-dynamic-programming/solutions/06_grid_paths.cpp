/*
 * Problem: Grid Paths
 * Source:  CSES - https://cses.fi/problemset/task/1638
 *
 * Task:    Count the number of paths from top-left to bottom-right in
 *          an n x n grid. You can move right or down. Some cells are traps ('*').
 *
 * Approach:
 *   State:      pathCount[i][j] = number of paths from (0,0) to (i,j)
 *   Transition: pathCount[i][j] = pathCount[i-1][j] + pathCount[i][j-1]
 *               (if cell is not a trap, otherwise 0)
 *   Base case:  pathCount[0][0] = 1 (if not a trap)
 *
 * Time:  O(n^2)
 * Space: O(n^2)
 */

#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int gridSize;
    cin >> gridSize;

    vector<string> grid(gridSize);
    for (auto &row : grid) cin >> row;

    // pathCount[i][j] = number of distinct paths from top-left to cell (i, j)
    vector<vector<long long>> pathCount(gridSize, vector<long long>(gridSize, 0));

    for (int row = 0; row < gridSize; row++) {
        for (int col = 0; col < gridSize; col++) {
            if (grid[row][col] == '*') {
                pathCount[row][col] = 0;
                continue;
            }
            if (row == 0 && col == 0) {
                pathCount[row][col] = 1;
                continue;
            }
            long long fromAbove = (row > 0) ? pathCount[row - 1][col] : 0;
            long long fromLeft = (col > 0) ? pathCount[row][col - 1] : 0;
            pathCount[row][col] = (fromAbove + fromLeft) % MOD;
        }
    }

    cout << pathCount[gridSize - 1][gridSize - 1] << "\n";
    return 0;
}
