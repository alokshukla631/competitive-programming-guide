// Problem: Increasing Array
// Link: https://cses.fi/problemset/task/1094

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements;
    cin >> numElements;

    long long totalMoves = 0;
    int previousValue;
    cin >> previousValue;

    // for each element, if it's smaller than the previous one we must increase it
    for (int i = 1; i < numElements; i++) {
        int currentValue;
        cin >> currentValue;
        if (currentValue < previousValue) {
            totalMoves += previousValue - currentValue;
        } else {
            previousValue = currentValue;
        }
    }

    cout << totalMoves << "\n";

    return 0;
}
