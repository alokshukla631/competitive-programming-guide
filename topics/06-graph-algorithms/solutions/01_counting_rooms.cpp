/*
 * Problem: Counting Rooms
 * Link: https://cses.fi/problemset/task/1192
 *
 * Approach:
 * - Grid-based connected components problem
 * - Iterate through every cell. When we find an unvisited floor cell ('.'),
 *   run BFS/DFS to mark all connected floor cells as visited.
 * - Each time we start a new BFS/DFS, that's one more room.
 * - We use BFS here to avoid stack overflow on large grids.
 *
 * Time: O(N*M)
 */

#include <iostream>
#include <queue>

using namespace std;

int numRows, numCols;
char grid[1005][1005];
bool isVisited[1005][1005];

// Direction arrays for up, down, left, right movement
int rowDelta[] = {-1, 1, 0, 0};
int colDelta[] = {0, 0, -1, 1};

void bfs(int startRow, int startCol) {
    queue<pair<int, int>> bfsQueue;
    bfsQueue.push({startRow, startCol});
    isVisited[startRow][startCol] = true;

    while (!bfsQueue.empty()) {
        auto [currentRow, currentCol] = bfsQueue.front();
        bfsQueue.pop();

        // Explore all four adjacent cells
        for (int direction = 0; direction < 4; direction++) {
            int nextRow = currentRow + rowDelta[direction];
            int nextCol = currentCol + colDelta[direction];

            // Check bounds, floor cell, and not yet visited
            if (nextRow >= 0 && nextRow < numRows && nextCol >= 0 && nextCol < numCols &&
                grid[nextRow][nextCol] == '.' && !isVisited[nextRow][nextCol]) {
                isVisited[nextRow][nextCol] = true;
                bfsQueue.push({nextRow, nextCol});
            }
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> numRows >> numCols;
    for (int i = 0; i < numRows; i++)
        cin >> grid[i];

    int roomCount = 0;
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j < numCols; j++) {
            // Each unvisited floor cell starts a new room
            if (grid[i][j] == '.' && !isVisited[i][j]) {
                bfs(i, j);
                roomCount++;
            }
        }
    }

    cout << roomCount << "\n";
    return 0;
}
