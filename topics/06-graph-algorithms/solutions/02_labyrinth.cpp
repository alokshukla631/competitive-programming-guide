/*
 * Problem: Labyrinth
 * Link: https://cses.fi/problemset/task/1193
 *
 * Approach:
 * - BFS from 'A' to find shortest path to 'B' on a grid.
 * - Track parent direction for each cell to reconstruct the path.
 * - BFS guarantees shortest path since all moves have cost 1.
 *
 * Time: O(N*M)
 */

#include <iostream>
#include <queue>
#include <algorithm>
#include <cstring>

using namespace std;

int numRows, numCols;
char grid[1005][1005];
int parentDirection[1005][1005]; // stores direction index used to reach this cell
bool isVisited[1005][1005];

// Direction arrays for up, down, left, right movement
int rowDelta[] = {-1, 1, 0, 0};
int colDelta[] = {0, 0, -1, 1};
char directionLabel[] = {'U', 'D', 'L', 'R'};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> numRows >> numCols;
    int startRow, startCol, endRow, endCol;

    for (int i = 0; i < numRows; i++) {
        cin >> grid[i];
        for (int j = 0; j < numCols; j++) {
            if (grid[i][j] == 'A') { startRow = i; startCol = j; }
            if (grid[i][j] == 'B') { endRow = i; endCol = j; }
        }
    }

    memset(parentDirection, -1, sizeof(parentDirection));
    queue<pair<int, int>> bfsQueue;
    bfsQueue.push({startRow, startCol});
    isVisited[startRow][startCol] = true;

    // BFS to explore all reachable cells from start
    while (!bfsQueue.empty()) {
        auto [currentRow, currentCol] = bfsQueue.front();
        bfsQueue.pop();

        // Stop early if we reached the destination
        if (currentRow == endRow && currentCol == endCol) break;

        for (int direction = 0; direction < 4; direction++) {
            int nextRow = currentRow + rowDelta[direction];
            int nextCol = currentCol + colDelta[direction];

            // Check bounds, not a wall, and not yet visited
            if (nextRow >= 0 && nextRow < numRows && nextCol >= 0 && nextCol < numCols &&
                grid[nextRow][nextCol] != '#' && !isVisited[nextRow][nextCol]) {
                isVisited[nextRow][nextCol] = true;
                parentDirection[nextRow][nextCol] = direction;
                bfsQueue.push({nextRow, nextCol});
            }
        }
    }

    if (!isVisited[endRow][endCol]) {
        cout << "NO\n";
        return 0;
    }

    cout << "YES\n";

    // Reconstruct path by tracing parent directions from end back to start
    string path;
    int traceRow = endRow, traceCol = endCol;
    while (traceRow != startRow || traceCol != startCol) {
        int direction = parentDirection[traceRow][traceCol];
        path += directionLabel[direction];
        // Move backwards: reverse the direction to get the previous cell
        traceRow -= rowDelta[direction];
        traceCol -= colDelta[direction];
    }
    reverse(path.begin(), path.end());
    cout << path.size() << "\n" << path << "\n";

    return 0;
}
