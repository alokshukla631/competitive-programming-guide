// CSES - Nim Game II
// https://cses.fi/problemset/task/1098
//
// Approach:
//   Like Nim, but each turn a player may remove 1, 2, or 3 stones from a
//   single pile. We use Sprague-Grundy theory.
//
//   For a single pile of size k with allowed moves {1, 2, 3}:
//     grundy(0) = 0
//     grundy(k) = mex({grundy(k-1), grundy(k-2), grundy(k-3)})
//
//   Computing a few Sprague-Grundy values:
//     grundy(0) = 0
//     grundy(1) = mex({0}) = 1
//     grundy(2) = mex({0,1}) = 2
//     grundy(3) = mex({0,1,2}) = 3
//     grundy(4) = mex({1,2,3}) = 0
//     grundy(5) = mex({0,2,3}) = 1
//     ...
//   The pattern repeats with period 4: grundy(k) = k % 4.
//
//   For multiple independent piles, the overall Grundy value is the XOR of
//   individual Grundy values. First player wins iff this XOR is non-zero.
//
// Time:  O(t * n)
// Space: O(1)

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

        // XOR the Sprague-Grundy values of each pile
        // For moves {1,2,3}, the Grundy value of a pile of size k is k % 4
        int xorTotal = 0;
        for (int i = 0; i < numPiles; i++) {
            int pileSize;
            cin >> pileSize;
            // Sprague-Grundy value for this pile: pileSize mod 4
            xorTotal ^= (pileSize % 4);
        }

        // first player wins iff combined Grundy value is non-zero
        cout << (xorTotal != 0 ? "first" : "second") << "\n";
    }

    return 0;
}
