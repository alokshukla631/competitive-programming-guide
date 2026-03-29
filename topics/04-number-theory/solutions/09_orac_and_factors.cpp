/*
 * Codeforces 1350A - Orac and Factors
 * https://codeforces.com/problemset/problem/1350/A
 *
 * Approach:
 * We have a number n and perform k operations. Each operation:
 *   n = n + (smallest prime factor of n)
 *
 * Key observation:
 * - If n is even, the smallest prime factor is 2. Adding 2 to an even number
 *   gives another even number. So after the first time n becomes even,
 *   all subsequent operations just add 2.
 * - If n is odd, its smallest prime factor is some odd prime p.
 *   n + p is even (odd + odd = even). So after one operation, n becomes even,
 *   and then all remaining k-1 operations add 2.
 *
 * Algorithm:
 * - If n is even: answer = n + 2*k
 * - If n is odd: find smallest prime factor p of n,
 *   then answer = (n + p) + 2*(k-1) = n + p + 2*k - 2
 *
 * Finding smallest prime factor of an odd number: just check divisibility
 * starting from 3 up to sqrt(n). If none found, n itself is prime.
 */

#include <iostream>

using namespace std;

// Find the smallest prime factor of a given number
long long findSmallestPrimeFactor(long long number) {
    if (number % 2 == 0) return 2;
    for (long long candidate = 3; candidate * candidate <= number; candidate += 2) {
        if (number % candidate == 0) return candidate;
    }
    return number; // number itself is prime
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTestCases;
    cin >> numTestCases;
    while (numTestCases--) {
        long long number, numOperations;
        cin >> number >> numOperations;
        if (number % 2 == 0) {
            // Already even: every operation adds 2
            cout << number + 2 * numOperations << "\n";
        } else {
            // Odd: first operation adds smallest prime factor (making it even),
            // then remaining k-1 operations each add 2
            long long smallestPrime = findSmallestPrimeFactor(number);
            cout << number + smallestPrime + 2 * (numOperations - 1) << "\n";
        }
    }
    return 0;
}
