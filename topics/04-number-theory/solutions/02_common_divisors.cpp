/*
 * CSES - Common Divisors
 * https://cses.fi/problemset/task/1081
 *
 * Approach:
 * Find the maximum GCD of any pair of elements in the array.
 * Brute-force checking all pairs is O(n^2) which is too slow for n=1e6.
 *
 * Instead, count how many array elements are divisible by each number g
 * (from largest to smallest). The first g that has at least 2 multiples
 * in the array is the answer.
 *
 * We build a frequency array freq[x] = how many times x appears, then
 * for each g from max down to 1, count how many elements are divisible by g
 * by summing freq[g] + freq[2g] + freq[3g] + ...
 * This is O(max * log(max)) total, similar to a harmonic series.
 */

#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements;
    cin >> numElements;

    const int MAX_VALUE = 1000001;
    vector<int> frequency(MAX_VALUE, 0);
    for (int i = 0; i < numElements; i++) {
        int value;
        cin >> value;
        frequency[value]++;
    }

    // Check each candidate GCD from largest to smallest
    for (int candidateGcd = MAX_VALUE - 1; candidateGcd >= 1; candidateGcd--) {
        int divisibleCount = 0;
        // Count how many array elements are divisible by candidateGcd
        for (int multiple = candidateGcd; multiple < MAX_VALUE; multiple += candidateGcd) {
            divisibleCount += frequency[multiple];
        }
        // If at least 2 elements share this divisor, it is the max GCD
        if (divisibleCount >= 2) {
            cout << candidateGcd << "\n";
            return 0;
        }
    }

    cout << 1 << "\n";
    return 0;
}
