// Problem: Weird Algorithm
// Link: https://cses.fi/problemset/task/1068

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long long currentValue;
    cin >> currentValue;

    // simulate the Collatz sequence until we reach 1
    cout << currentValue;
    while (currentValue != 1) {
        if (currentValue % 2 == 0) {
            currentValue /= 2;
        } else {
            currentValue = 3 * currentValue + 1;
        }
        cout << ' ' << currentValue;
    }
    cout << "\n";

    return 0;
}
