// CSES - Point Location Test
// https://cses.fi/problemset/task/2189
//
// Approach:
//   Given a line defined by points P1 and P2, and a query point P3,
//   determine whether P3 is to the left of, to the right of, or on the
//   directed line from P1 to P2.
//
//   We compute the cross product of vectors (P2 - P1) and (P3 - P1):
//     crossProduct = (p2x - p1x) * (p3y - p1y) - (p2y - p1y) * (p3x - p1x)
//
//   - If crossProduct > 0: P3 is to the LEFT
//   - If crossProduct < 0: P3 is to the RIGHT
//   - If crossProduct == 0: P3 is ON the line (TOUCH)
//
// Time:  O(t) for t test cases
// Space: O(1)

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTests;
    cin >> numTests;

    while (numTests--) {
        long long p1x, p1y, p2x, p2y, p3x, p3y;
        cin >> p1x >> p1y >> p2x >> p2y >> p3x >> p3y;

        // cross product of vectors (P2 - P1) and (P3 - P1)
        // determines which side of the directed line P3 falls on
        long long crossProduct = (p2x - p1x) * (p3y - p1y) - (p2y - p1y) * (p3x - p1x);

        if (crossProduct > 0) {
            cout << "LEFT\n";
        } else if (crossProduct < 0) {
            cout << "RIGHT\n";
        } else {
            cout << "TOUCH\n";
        }
    }

    return 0;
}
