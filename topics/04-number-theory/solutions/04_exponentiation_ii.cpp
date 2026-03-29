/*
 * CSES - Exponentiation II
 * https://cses.fi/problemset/task/1712
 *
 * Approach:
 * Compute a^(b^c) mod 1e9+7.
 *
 * By Fermat's Little Theorem, for prime p and gcd(a, p) = 1:
 *   a^(p-1) ≡ 1 (mod p)
 *
 * So a^x mod p = a^(x mod (p-1)) mod p.
 *
 * Therefore: a^(b^c) mod p = a^(b^c mod (p-1)) mod p.
 *
 * Step 1: Compute reducedExponent = b^c mod (p-1) using binary exponentiation
 * Step 2: Compute a^reducedExponent mod p using binary exponentiation
 *
 * Edge case: if a is divisible by p, the result is 0.
 * But since p = 1e9+7 and a <= 1e9, this only happens when a = 0,
 * which is not in the input range (a >= 1). So no special handling needed,
 * but we handle a % p == 0 naturally.
 */

#include <iostream>

using namespace std;

long long MOD = 1000000007;

// Binary exponentiation: computes baseValue^exponent % modulus in O(log exponent)
long long fastPower(long long baseValue, long long exponent, long long modulus) {
    long long result = 1;
    baseValue %= modulus;
    while (exponent > 0) {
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
        long long baseValue, powerBase, powerExponent;
        cin >> baseValue >> powerBase >> powerExponent;
        // Compute b^c mod (MOD - 1) using Fermat's little theorem
        long long reducedExponent = fastPower(powerBase, powerExponent, MOD - 1);
        // Compute a^reducedExponent mod MOD
        cout << fastPower(baseValue, reducedExponent, MOD) << "\n";
    }
    return 0;
}
