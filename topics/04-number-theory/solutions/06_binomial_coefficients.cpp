/*
 * CSES - Binomial Coefficients
 * https://cses.fi/problemset/task/1079
 *
 * Approach:
 * Precompute factorials and inverse factorials up to 1e6.
 * For each query (a, b), answer is C(a, b) = a! / (b! * (a-b)!) mod 1e9+7.
 *
 * We precompute:
 *   factorial[i] = i! mod p
 *   invFactorial[i] = (i!)^(-1) mod p
 *
 * To get all inverse factorials efficiently:
 *   1. Compute invFactorial[MAX-1] = fastPower(factorial[MAX-1], p-2, p)
 *   2. For i from MAX-2 down to 0: invFactorial[i] = invFactorial[i+1] * (i+1) mod p
 *
 * Then C(n, r) = factorial[n] * invFactorial[r] * invFactorial[n-r] mod p.
 */

#include <iostream>

using namespace std;

long long MOD = 1000000007;
const int MAX = 1000001;

long long factorial[MAX], invFactorial[MAX];

// Binary exponentiation: computes baseValue^exponent % modulus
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

// Precompute factorial and inverse factorial arrays for fast nCr queries
void precomputeFactorials() {
    factorial[0] = 1;
    for (int i = 1; i < MAX; i++) {
        factorial[i] = factorial[i - 1] * i % MOD;
    }
    // Compute inverse of the largest factorial using Fermat's little theorem
    invFactorial[MAX - 1] = fastPower(factorial[MAX - 1], MOD - 2, MOD);
    // Build remaining inverse factorials by going backwards
    for (int i = MAX - 2; i >= 0; i--) {
        invFactorial[i] = invFactorial[i + 1] * (i + 1) % MOD;
    }
}

// Compute binomial coefficient C(n, r) mod MOD
long long binomialCoefficient(int n, int r) {
    if (r < 0 || r > n) return 0;
    return factorial[n] % MOD * invFactorial[r] % MOD * invFactorial[n - r] % MOD;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    precomputeFactorials();

    int numQueries;
    cin >> numQueries;
    while (numQueries--) {
        int totalItems, chosenItems;
        cin >> totalItems >> chosenItems;
        cout << binomialCoefficient(totalItems, chosenItems) << "\n";
    }
    return 0;
}
