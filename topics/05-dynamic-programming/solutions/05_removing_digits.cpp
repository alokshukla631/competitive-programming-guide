/*
 * Problem: Removing Digits
 * Source:  CSES - https://cses.fi/problemset/task/1637
 *
 * Task:    Given an integer n, at each step subtract one of its digits
 *          from it. Find the minimum number of steps to reach 0.
 *
 * Approach:
 *   State:      minSteps[i] = minimum steps to reduce i to 0
 *   Transition: minSteps[i] = min(minSteps[i - digit] + 1) for each
 *               nonzero digit of i
 *   Base case:  minSteps[0] = 0
 *
 * Time:  O(n * number_of_digits) ~ O(n * 7)
 * Space: O(n)
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int targetNumber;
    cin >> targetNumber;

    const int INF = 1e9;
    // minSteps[i] = fewest subtractions to reduce i to zero
    vector<int> minSteps(targetNumber + 1, INF);
    minSteps[0] = 0;

    for (int current = 1; current <= targetNumber; current++) {
        // Extract each digit of current and try subtracting it
        int remaining = current;
        while (remaining > 0) {
            int digit = remaining % 10;
            if (digit > 0) {
                minSteps[current] = min(minSteps[current], minSteps[current - digit] + 1);
            }
            remaining /= 10;
        }
    }

    cout << minSteps[targetNumber] << "\n";
    return 0;
}
