/*
 * Problem: Rectangle Cutting
 * Source:  CSES - https://cses.fi/problemset/task/1744
 *
 * Task:    Given an a x b rectangle, find the minimum number of cuts needed
 *          so that every piece is a square.
 *
 * Approach:
 *   Try every possible horizontal cut and every possible vertical cut,
 *   and take the minimum over all of them.
 *
 *   State:      minCuts[h][w] = minimum cuts to partition an h x w rectangle
 *               into squares
 *   Transition: Horizontal cut at row k: minCuts[h][w] = minCuts[k][w] + minCuts[h-k][w] + 1
 *               Vertical cut at col k:   minCuts[h][w] = minCuts[h][k] + minCuts[h][w-k] + 1
 *   Base case:  minCuts[s][s] = 0 (a square needs no cuts)
 *
 * Time:  O(a * b * (a + b))
 * Space: O(a * b)
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int height, width;
    cin >> height >> width;

    // minCuts[h][w] = fewest cuts to divide an h x w rectangle into all squares
    vector<vector<int>> minCuts(height + 1, vector<int>(width + 1, 1e9));

    for (int h = 1; h <= height; h++) {
        for (int w = 1; w <= width; w++) {
            // Already a square, no cuts needed
            if (h == w) {
                minCuts[h][w] = 0;
                continue;
            }

            // Try every horizontal cut (split into top k rows and bottom h-k rows)
            for (int k = 1; k < h; k++) {
                minCuts[h][w] = min(minCuts[h][w], minCuts[k][w] + minCuts[h - k][w] + 1);
            }

            // Try every vertical cut (split into left k cols and right w-k cols)
            for (int k = 1; k < w; k++) {
                minCuts[h][w] = min(minCuts[h][w], minCuts[h][k] + minCuts[h][w - k] + 1);
            }
        }
    }

    cout << minCuts[height][width] << "\n";
    return 0;
}
