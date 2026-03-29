/*
 * CSES - Creating Strings
 * https://cses.fi/problemset/task/1622
 *
 * Approach:
 * Generate all distinct permutations of the given string in alphabetical order.
 *
 * Steps:
 * 1. Sort the string.
 * 2. Use next_permutation to generate all permutations.
 * 3. Since next_permutation handles duplicates correctly (it generates each
 *    distinct permutation exactly once when starting from a sorted string),
 *    we just iterate until it returns false.
 *
 * The number of distinct permutations is n! / (c1! * c2! * ... * ck!)
 * where ci is the count of each distinct character. The constraint guarantees
 * this fits within reasonable limits (string length up to 8, so at most 8! = 40320).
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string inputString;
    cin >> inputString;

    // Sort to ensure we start from the lexicographically smallest permutation
    sort(inputString.begin(), inputString.end());

    // Generate all distinct permutations in sorted order
    vector<string> permutations;
    do {
        permutations.push_back(inputString);
    } while (next_permutation(inputString.begin(), inputString.end()));

    // Output the count followed by each permutation
    cout << permutations.size() << "\n";
    for (const string& permutation : permutations) {
        cout << permutation << "\n";
    }
    return 0;
}
