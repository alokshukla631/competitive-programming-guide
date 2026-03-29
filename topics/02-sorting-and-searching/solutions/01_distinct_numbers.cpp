// Problem: Distinct Numbers
// Link: https://cses.fi/problemset/task/1621
//
// Approach:
// Sort the array, then use std::unique to collapse consecutive duplicates.
// The distance from begin to the unique-end iterator gives the distinct count.
// Time: O(n log n)

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements;
    cin >> numElements;

    vector<int> values(numElements);
    for (int i = 0; i < numElements; i++) {
        cin >> values[i];
    }

    // Sort and remove consecutive duplicates to count distinct values
    sort(values.begin(), values.end());
    int distinctCount = unique(values.begin(), values.end()) - values.begin();

    cout << distinctCount << "\n";
    return 0;
}
