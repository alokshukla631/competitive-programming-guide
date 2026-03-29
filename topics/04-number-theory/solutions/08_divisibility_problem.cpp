/*
 * Codeforces 1328A - Divisibility Problem
 * https://codeforces.com/problemset/problem/1328/A
 *
 * Approach:
 * Given a and b, find the minimum number of moves to make a divisible by b,
 * where each move increments a by 1.
 *
 * If a is already divisible by b, the answer is 0.
 * Otherwise, we need to reach the next multiple of b that is >= a.
 * The next multiple of b >= a is: ceil(a/b) * b = a + (b - a%b).
 * So the answer is (b - a%b) % b.
 *
 * The "% b" at the end handles the case when a%b == 0 (already divisible).
 */

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTestCases;
    cin >> numTestCases;
    while (numTestCases--) {
        int dividend, divisor;
        cin >> dividend >> divisor;
        // Compute remainder and find how many increments to reach next multiple
        int remainder = dividend % divisor;
        cout << (remainder == 0 ? 0 : divisor - remainder) << "\n";
    }
    return 0;
}
