// Problem: Two Knights
// Link: https://cses.fi/problemset/task/1072

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numRows;
    cin >> numRows;

    for (long long boardSize = 1; boardSize <= numRows; boardSize++) {
        // total ways to place 2 knights on the board
        long long totalPairs = boardSize * boardSize * (boardSize * boardSize - 1) / 2;

        // subtract attacking pairs: each 2x3 or 3x2 rectangle has 2 attacking configs
        long long attackingPairs = 0;
        if (boardSize >= 3) {
            attackingPairs = 4 * (boardSize - 1) * (boardSize - 2);
        }

        cout << totalPairs - attackingPairs << "\n";
    }

    return 0;
}
