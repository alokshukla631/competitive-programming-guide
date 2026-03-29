/*
 * CSES - Counting Divisors
 * https://cses.fi/problemset/task/1713
 *
 * Approach:
 * For each query number n (up to 1e6), count its divisors.
 * We precompute the smallest prime factor (SPF) for all numbers up to 1e6
 * using a sieve, then factorize each query number in O(log n) time.
 * The number of divisors of n = p1^a1 * p2^a2 * ... is (a1+1)*(a2+1)*...
 */

#include <iostream>
#include <numeric>

using namespace std;

const int MAX_VALUE = 1000001;
int smallestPrime[MAX_VALUE];

// Build smallest prime factor sieve for all numbers up to MAX_VALUE
void buildSmallestPrimeFactor() {
    iota(smallestPrime, smallestPrime + MAX_VALUE, 0);
    for (int i = 2; i * i < MAX_VALUE; i++) {
        if (smallestPrime[i] == i) { // i is prime
            for (int j = i * i; j < MAX_VALUE; j += i) {
                if (smallestPrime[j] == j) smallestPrime[j] = i;
            }
        }
    }
}

// Count divisors by factorizing n using the precomputed smallest prime factors
int countDivisors(int number) {
    int divisorCount = 1;
    while (number > 1) {
        int primeFactor = smallestPrime[number];
        int primeExponent = 0;
        // Extract the full power of this prime factor
        while (number % primeFactor == 0) {
            number /= primeFactor;
            primeExponent++;
        }
        // Multiply by (exponent + 1) for divisor count formula
        divisorCount *= (primeExponent + 1);
    }
    return divisorCount;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    buildSmallestPrimeFactor();

    int numQueries;
    cin >> numQueries;
    while (numQueries--) {
        int queryValue;
        cin >> queryValue;
        cout << countDivisors(queryValue) << "\n";
    }
    return 0;
}
