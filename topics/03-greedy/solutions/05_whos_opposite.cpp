// Problem: Who's Opposite? (CF 1560B)
// Link: https://codeforces.com/problemset/problem/1560/B

#include <iostream>
#include <cstdlib>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTestCases;
    cin >> numTestCases;
    while (numTestCases--) {
        int personA, personB, personC;
        cin >> personA >> personB >> personC;

        // Since A and B sit directly opposite each other,
        // the total number of people in the circle is twice the gap
        int totalPeople = 2 * abs(personA - personB);

        if (personC > totalPeople) {
            // Person C doesn't exist in a circle of this size
            cout << -1 << "\n";
        } else {
            // Find who sits opposite C by shifting halfway around the circle.
            // Convert to 0-indexed, add half the circle, wrap around, convert back.
            int oppositeOfC = (personC - 1 + totalPeople / 2) % totalPeople + 1;
            cout << oppositeOfC << "\n";
        }
    }
    return 0;
}
