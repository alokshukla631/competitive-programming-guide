// Problem: Watermelon
// Link: https://codeforces.com/problemset/problem/4/A

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int watermelonWeight;
    cin >> watermelonWeight;

    // check if we can split into two positive even parts
    // needs to be at least 4 and even (w=2 fails since 2=1+1 aren't both even)
    if (watermelonWeight >= 4 && watermelonWeight % 2 == 0) {
        cout << "YES" << "\n";
    } else {
        cout << "NO" << "\n";
    }

    return 0;
}
