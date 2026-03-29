// CSES: Finding Periods
// https://cses.fi/problemset/task/1733
// Find all periods of a string.
// A period p means that s[i] = s[i+p] for all valid i, i.e., the string
// can be constructed by repeating a prefix of length p (possibly truncated).
//
// Key insight using KMP failure function:
// The failure function chain from position n-1 gives all border lengths.
// If b is a border length, then (n - b) is a period, because the prefix
// of length b equals the suffix of length b, meaning the string repeats
// with period (n - b).
// Additionally, n itself is always a (trivial) period.
// We collect all periods from the border chain and sort them.

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Build the KMP failure function.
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

    // Each border length b gives a period of (textLength - b).
    // Follow the failure function chain from the last position to get all borders.
    // The trivial period textLength comes from the border of length 0 (no border).
    vector<int> periods;

    int currentBorder = failureFunction[textLength - 1];
    while (currentBorder > 0) {
        periods.push_back(textLength - currentBorder);
        currentBorder = failureFunction[currentBorder - 1];
    }
    periods.push_back(textLength);  // trivial period: the full length

    // Sort periods in increasing order
    sort(periods.begin(), periods.end());

    for (int i = 0; i < (int)periods.size(); i++) {
        if (i > 0) cout << " ";
        cout << periods[i];
    }
    cout << "\n";

    return 0;
}
