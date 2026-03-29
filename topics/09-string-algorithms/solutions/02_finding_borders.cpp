// CSES: Finding Borders
// https://cses.fi/problemset/task/1732
// Find all border lengths of a string.
// A border is a proper prefix that is also a suffix.
// We use the KMP failure function and follow the chain from the last position.

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Build the KMP failure function.
// failureFunction[i] = length of the longest proper prefix of s[0..i]
// that is also a suffix of s[0..i].
vector<int> buildFailureFunction(const string &text) {
    int textLength = text.size();
    vector<int> failureFunction(textLength, 0);

    int matchLength = 0;
    int i = 1;

    while (i < textLength) {
        if (text[i] == text[matchLength]) {
            matchLength++;
            failureFunction[i] = matchLength;
            i++;
        } else {
            if (matchLength != 0) {
                matchLength = failureFunction[matchLength - 1];
            } else {
                failureFunction[i] = 0;
                i++;
            }
        }
    }
    return failureFunction;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string text;
    cin >> text;

    int textLength = text.size();
    vector<int> failureFunction = buildFailureFunction(text);

    // The borders of the entire string form a chain:
    // failureFunction[n-1] gives the longest border,
    // failureFunction[failureFunction[n-1] - 1] gives the next longest, etc.
    // We collect them all, then print in increasing order.
    vector<int> borderLengths;
    int currentBorder = failureFunction[textLength - 1];

    while (currentBorder > 0) {
        borderLengths.push_back(currentBorder);
        currentBorder = failureFunction[currentBorder - 1];
    }

    // Print border lengths in increasing order
    for (int i = (int)borderLengths.size() - 1; i >= 0; i--) {
        cout << borderLengths[i];
        if (i > 0) cout << " ";
    }
    cout << "\n";

    return 0;
}
