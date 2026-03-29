// CSES: Longest Palindrome
// https://cses.fi/problemset/task/1111
// Find the longest palindromic substring using Manacher's algorithm.
//
// Manacher's algorithm finds the longest palindrome centered at each position
// in O(n) time. To handle both odd and even length palindromes uniformly,
// we insert a sentinel character '#' between every pair of characters
// (and at the start/end), transforming e.g. "abba" into "#a#b#b#a#".
// Every palindrome in the original string becomes an odd-length palindrome
// in the transformed string.
//
// The algorithm maintains a "rightmost palindrome" seen so far (centered at
// centerPos extending to rightBoundary). For each new position i:
// - If i < rightBoundary, we can use the mirror position's radius as a starting point.
// - Then we try to expand the palindrome centered at i.
// - If i + radius > rightBoundary, we update centerPos and rightBoundary.

#include <iostream>
#include <vector>
#include <string>

using namespace std;

string longestPalindrome(const string &original) {
    int originalLength = original.size();
    if (originalLength == 0) return "";

    // Build transformed string with sentinels:
    // "abc" -> "^#a#b#c#$" where ^ and $ are unique boundary markers
    string transformed = "^#";
    for (int i = 0; i < originalLength; i++) {
        transformed += original[i];
        transformed += '#';
    }
    transformed += '$';

    int transformedLength = transformed.size();
    vector<int> palindromeRadius(transformedLength, 0);

    int centerPos = 0;      // center of the rightmost palindrome
    int rightBoundary = 0;  // right edge of the rightmost palindrome

    for (int i = 1; i < transformedLength - 1; i++) {
        // Mirror of i with respect to centerPos
        int mirrorPos = 2 * centerPos - i;

        if (i < rightBoundary) {
            // We know at least this much from the mirror
            palindromeRadius[i] = min(rightBoundary - i, palindromeRadius[mirrorPos]);
        }

        // Try to expand the palindrome centered at i
        while (transformed[i + palindromeRadius[i] + 1] == transformed[i - palindromeRadius[i] - 1]) {
            palindromeRadius[i]++;
        }

        // Update the rightmost palindrome if we expanded past rightBoundary
        if (i + palindromeRadius[i] > rightBoundary) {
            centerPos = i;
            rightBoundary = i + palindromeRadius[i];
        }
    }

    // Find the position with the maximum palindrome radius
    int maxRadius = 0;
    int bestCenter = 0;
    for (int i = 1; i < transformedLength - 1; i++) {
        if (palindromeRadius[i] > maxRadius) {
            maxRadius = palindromeRadius[i];
            bestCenter = i;
        }
    }

    // Convert back to original string indices.
    // In the transformed string, position i corresponds to original index (i - 2) / 2
    // when i is at an original character (i.e., i is even in "#a#b#" indexing).
    // The palindrome in the original starts at (bestCenter - maxRadius) / 2
    // and has length maxRadius.
    int startInOriginal = (bestCenter - maxRadius) / 2;
    return original.substr(startInOriginal, maxRadius);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string text;
    cin >> text;

    cout << longestPalindrome(text) << "\n";

    return 0;
}
