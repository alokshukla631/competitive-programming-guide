// Problem: Bit Strings
// Link: https://cses.fi/problemset/task/1617

#include <iostream>

using namespace std;

const long long MOD = 1e9 + 7;

// binary exponentiation (repeated squaring) to compute base^exp % mod
long long modPow(long long base, long long exponent, long long mod) {
    long long result = 1;
    base %= mod;
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = result * base % mod;
        }
        base = base * base % mod;
        exponent /= 2;
    }
    return result;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int stringLength;
    cin >> stringLength;

    // number of binary strings of length n is 2^n mod 10^9+7
    cout << modPow(2, stringLength, MOD) << "\n";

    return 0;
}
