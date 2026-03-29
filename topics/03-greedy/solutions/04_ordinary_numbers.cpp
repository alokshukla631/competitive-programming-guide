// Problem: Ordinary Numbers (CF 1520B)
// Link: https://codeforces.com/problemset/problem/1520/B

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTestCases;
    cin >> numTestCases;
    while (numTestCases--) {
        long long upperBound;
        cin >> upperBound;

        int ordinaryCount = 0;
        // Generate all repdigit numbers (all digits the same).
        // For each length 1..9, there are 9 repdigits (digits 1 through 9).
        for (int digitLength = 1; digitLength <= 9; digitLength++) {
            for (int repeatedDigit = 1; repeatedDigit <= 9; repeatedDigit++) {
                // Build the repdigit by appending the same digit repeatedly
                long long repdigitNumber = 0;
                for (int i = 0; i < digitLength; i++)
                    repdigitNumber = repdigitNumber * 10 + repeatedDigit;

                if (repdigitNumber <= upperBound)
                    ordinaryCount++;
            }
        }

        cout << ordinaryCount << "\n";
    }
    return 0;
}
