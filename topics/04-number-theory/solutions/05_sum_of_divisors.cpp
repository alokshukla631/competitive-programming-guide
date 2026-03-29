/*
 * CSES - Sum of Divisors
 * https://cses.fi/problemset/task/1082
 *
 * Approach:
 * We need: sum of sigma(k) for k = 1 to n, where sigma(k) = sum of divisors of k.
 *
 * Rewrite: for each divisor d from 1 to n, d appears as a divisor of d, 2d, 3d, ...
 * So the total sum = sum over d=1..n of d * floor(n/d).
 *
 * Naively this is O(n), too slow for n up to 1e12.
 *
 * Floor division grouping trick: floor(n/d) takes only O(sqrt(n)) distinct values.
 * For each distinct value v = floor(n/d), find the range [lo, hi] where floor(n/d) = v.
 * The sum of d from lo to hi is (lo + hi) * (hi - lo + 1) / 2, multiplied by v.
 *
 * Given a current lo, the value v = n / lo, and hi = n / v.
 * This gives O(sqrt(n)) groups.
 *
 * We compute everything mod 1e9+7. We need modular inverse of 2 for the
 * arithmetic series sum formula.
 */

#include <iostream>

using namespace std;

long long MOD = 1000000007;
// Modular inverse of 2 mod 1e9+7: since MOD is odd, (MOD+1)/2 works
long long INVERSE_TWO = (MOD + 1) / 2;

// Compute the sum lo + (lo+1) + ... + hi, all mod MOD
long long arithmeticRangeSum(long long lo, long long hi) {
    long long rangeLength = (hi - lo + 1) % MOD;
    long long endpointSum = ((lo % MOD) + (hi % MOD)) % MOD;
    return endpointSum % MOD * rangeLength % MOD * INVERSE_TWO % MOD;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long long totalNumber;
    cin >> totalNumber;

    long long totalSum = 0;
    long long lo = 1;
    while (lo <= totalNumber) {
        long long floorValue = totalNumber / lo;
        long long hi = totalNumber / floorValue;
        // All d in [lo, hi] have floor(n/d) = floorValue
        // Contribution = floorValue * (lo + lo+1 + ... + hi)
        long long groupContribution = (floorValue % MOD) % MOD * arithmeticRangeSum(lo, hi) % MOD;
        totalSum = (totalSum + groupContribution) % MOD;
        lo = hi + 1;
    }

    cout << totalSum << "\n";
    return 0;
}
