/*
 * CSES - Josephus Problem I
 * https://cses.fi/problemset/task/2162
 *
 * Approach:
 * n children stand in a circle. Every second child is removed until none remain.
 * Print the removal order.
 *
 * We simulate this using a vector.
 * Since n <= 2*10^5, a simple O(n^2) simulation works within time limits.
 *
 * Simple simulation approach:
 * - Maintain a vector of remaining children.
 * - Keep a current index. Each step, advance by 1 (to skip one person),
 *   remove the person at that index, and adjust the index.
 * - Repeat until the vector is empty.
 *
 * We move forward skipping one person each time and handle
 * wrap-around with modulo.
 */

#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numChildren;
    cin >> numChildren;

    // Initialize circle with children numbered 1 to n
    vector<int> circle(numChildren);
    iota(circle.begin(), circle.end(), 1);

    int currentIndex = 1; // start by removing the 2nd person (index 1)
    while (!circle.empty()) {
        currentIndex %= (int)circle.size();
        cout << circle[currentIndex];
        circle.erase(circle.begin() + currentIndex);
        if (!circle.empty()) {
            cout << " ";
            // After erasing, elements shift down. The element that was at
            // currentIndex+1 is now at currentIndex. Advance by 1 to skip
            // the next person in the circle.
            currentIndex = (currentIndex + 1);
        }
    }
    cout << "\n";
    return 0;
}
