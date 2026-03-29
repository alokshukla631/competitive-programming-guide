// CSES: String Matching
// https://cses.fi/problemset/task/1753
// Count occurrences of a pattern in a text using the KMP algorithm.

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Build the KMP failure (prefix) function.
// failureFunction[i] = length of the longest proper prefix of pattern[0..i]
// that is also a suffix of pattern[0..i].
// This lets us skip redundant comparisons when a mismatch occurs:
// instead of restarting from scratch, we jump back to the longest
// prefix that could still be part of a match.
vector<int> buildFailureFunction(const string &pattern) {
    int patternLength = pattern.size();
    vector<int> failureFunction(patternLength, 0);

    int matchLength = 0;  // length of the current matching prefix-suffix
    int i = 1;

    while (i < patternLength) {
        if (pattern[i] == pattern[matchLength]) {
            matchLength++;
            failureFunction[i] = matchLength;
            i++;
        } else {
            if (matchLength != 0) {
                // Fall back: the previous prefix-suffix might extend differently
                matchLength = failureFunction[matchLength - 1];
            } else {
                failureFunction[i] = 0;
                i++;
            }
        }
    }
    return failureFunction;
}

// Count how many times pattern appears in text using KMP.
// We maintain two pointers: one for text, one for pattern.
// On mismatch, we use the failure function to avoid re-scanning
// already matched characters.
int countMatches(const string &text, const string &pattern,
                 const vector<int> &failureFunction) {
    int textLength = text.size();
    int patternLength = pattern.size();
    int matchCount = 0;

    int textIdx = 0;     // current position in text
    int patIdx = 0;      // current position in pattern

    while (textIdx < textLength) {
        if (text[textIdx] == pattern[patIdx]) {
            textIdx++;
            patIdx++;
        }

        if (patIdx == patternLength) {
            // Full match found
            matchCount++;
            // Continue searching for overlapping matches
            patIdx = failureFunction[patIdx - 1];
        } else if (textIdx < textLength && text[textIdx] != pattern[patIdx]) {
            if (patIdx != 0) {
                patIdx = failureFunction[patIdx - 1];
            } else {
                textIdx++;
            }
        }
    }
    return matchCount;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string text, pattern;
    cin >> text >> pattern;

    vector<int> failureFunction = buildFailureFunction(pattern);
    cout << countMatches(text, pattern, failureFunction) << "\n";

    return 0;
}
