// CSES - Nim Game I
// https://cses.fi/problemset/task/1730
//
// Approach:
//   Classic Nim game. There are numPiles piles of stones. Two players alternate
//   turns; on each turn a player removes any positive number of stones from
//   a single pile. The player who takes the last stone wins.
//
//   By the Sprague-Grundy theorem for Nim, the first player wins if and only
//   if the XOR of all pile sizes is non-zero. If XOR is 0, the second player
//   has a winning strategy.
//
// Time:  O(t * n) per test case
// Space: O(1) extra

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTests;
    cin >> numTests;

    while (numTests--) {
        int numPiles;
        cin >> numPiles;

        // XOR all pile sizes together to determine the Nim-value
        // Sprague-Grundy: first player wins iff xorTotal != 0
        int xorTotal = 0;
        for (int i = 0; i < numPiles; i++) {
            int pileSize;
            cin >> pileSize;
            xorTotal ^= pileSize;
        }

        cout << (xorTotal != 0 ? "first" : "second") << "\n";
    }

    return 0;
}
