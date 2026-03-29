/*
 * CSES - Exponentiation
 * https://cses.fi/problemset/task/1095
 *
 * Approach:
 * For each query, compute a^b mod 1e9+7 using binary exponentiation.
 * Binary exponentiation computes a^b in O(log b) by repeatedly squaring a
 * and multiplying into the result when the corresponding bit of b is set.
 */

#include <iostream>

using namespace std;

long long MOD = 1000000007;

// Binary exponentiation: computes baseValue^exponent % modulus in O(log exponent)
long long fastPower(long long baseValue, long long exponent, long long modulus) {
    long long result = 1;
    baseValue %= modulus;
    while (exponent > 0) {
        // If current bit is set, multiply result by base
        if (exponent & 1) result = result * baseValue % modulus;
        baseValue = baseValue * baseValue % modulus;
        exponent >>= 1;
    }
    return result;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numQueries;
    cin >> numQueries;
    while (numQueries--) {
        long long baseValue, exponent;
        cin >> baseValue >> exponent;
        cout << fastPower(baseValue, exponent, MOD) << "\n";
    }
    return 0;
}
