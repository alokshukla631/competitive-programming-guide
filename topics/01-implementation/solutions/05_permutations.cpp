// Problem: Permutations
// Link: https://cses.fi/problemset/task/1070

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements;
    cin >> numElements;

    if (numElements == 1) {
        cout << 1 << "\n";
    } else if (numElements <= 3) {
        cout << "NO SOLUTION" << "\n";
    } else {
        // print even numbers first, then odd numbers
        // this guarantees adjacent elements differ by at least 2
        for (int i = 2; i <= numElements; i += 2) {
            cout << i << ' ';
        }
        for (int i = 1; i <= numElements; i += 2) {
            cout << i << ' ';
        }
        cout << "\n";
    }

    return 0;
}
