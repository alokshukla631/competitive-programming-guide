/*
 * CSES - Forest Queries
 * https://cses.fi/problemset/task/1652
 *
 * Approach: 2D Prefix Sums
 * Build a 2D prefix sum grid where prefixSum[r][c] = number of trees in the
 * rectangle from (1,1) to (r,c). Use inclusion-exclusion to compute the
 * number of trees in any sub-rectangle.
 *
 * For a query with corners (row1, col1) to (row2, col2):
 *   answer = prefixSum[row2][col2]
 *          - prefixSum[row1-1][col2]
 *          - prefixSum[row2][col1-1]
 *          + prefixSum[row1-1][col1-1]
 *
 * O(n^2) build time, O(1) per query.
 */

#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int gridSize, numQueries;
    cin >> gridSize >> numQueries;

    // prefixSum[r][c] = number of trees in the rectangle (1,1) to (r,c)
    vector<vector<int>> prefixSum(gridSize + 1, vector<int>(gridSize + 1, 0));

    for (int row = 1; row <= gridSize; row++) {
        for (int col = 1; col <= gridSize; col++) {
            char cell;
            cin >> cell;

            // A tree is represented by '*', empty by '.'
            int isTree = (cell == '*') ? 1 : 0;

            // 2D prefix sum using inclusion-exclusion
            prefixSum[row][col] = isTree
                                + prefixSum[row - 1][col]
                                + prefixSum[row][col - 1]
                                - prefixSum[row - 1][col - 1];
        }
    }

    // Answer each query using the 2D prefix sum with inclusion-exclusion
    while (numQueries--) {
        int row1, col1, row2, col2;
        cin >> row1 >> col1 >> row2 >> col2;

        int treesInRect = prefixSum[row2][col2]
                        - prefixSum[row1 - 1][col2]
                        - prefixSum[row2][col1 - 1]
                        + prefixSum[row1 - 1][col1 - 1];

        cout << treesInRect << "\n";
    }

    return 0;
}
