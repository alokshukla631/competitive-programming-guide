// Problem: Kefa and First Steps (CF 580A)
// Link: https://codeforces.com/problemset/problem/580/A

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int arraySize;
    cin >> arraySize;

    vector<int> sequence(arraySize);
    for (auto& value : sequence) cin >> value;

    // Single pass to find the longest non-decreasing contiguous subarray.
    // Extend the current run if the next element keeps the non-decreasing order,
    // otherwise reset the run length back to 1.
    int longestRun = 1, currentRun = 1;
    for (int i = 1; i < arraySize; i++) {
        if (sequence[i] >= sequence[i - 1])
            currentRun++;
        else
            currentRun = 1;
        longestRun = max(longestRun, currentRun);
    }

    cout << longestRun << "\n";
    return 0;
}
