// Problem: Long Jumps (CF 1472C)
// Link: https://codeforces.com/problemset/problem/1472/C

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTestCases;
    cin >> numTestCases;
    while (numTestCases--) {
        int arraySize;
        cin >> arraySize;

        vector<long long> jumpValues(arraySize);
        for (auto& value : jumpValues) cin >> value;

        // Compute the total score achievable starting from each index.
        // Process right to left so we can reuse already-computed results.
        vector<long long> totalScore(arraySize);
        for (int i = arraySize - 1; i >= 0; i--) {
            long long landingIndex = i + jumpValues[i];
            if (landingIndex < arraySize)
                // We land inside the array, so add the score from landing position
                totalScore[i] = jumpValues[i] + totalScore[landingIndex];
            else
                // We jump out of bounds, so we just collect this cell's value
                totalScore[i] = jumpValues[i];
        }

        // The answer is the best starting index
        cout << *max_element(totalScore.begin(), totalScore.end()) << "\n";
    }
    return 0;
}
