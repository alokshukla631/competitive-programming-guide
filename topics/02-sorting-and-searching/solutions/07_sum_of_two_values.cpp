// Problem: Sum of Two Values
// Link: https://cses.fi/problemset/task/1640
//
// Approach:
// For each element, check if (targetSum - currentValue) was already seen.
// Use a hash map storing value -> 1-based index for O(1) lookups.
// Time: O(n) expected

#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements, targetSum;
    cin >> numElements >> targetSum;

    // Map each seen value to its 1-based index
    unordered_map<int, int> seenValues;

    for (int i = 1; i <= numElements; i++) {
        int currentValue;
        cin >> currentValue;

        int neededComplement = targetSum - currentValue;
        if (seenValues.count(neededComplement)) {
            cout << seenValues[neededComplement] << " " << i << "\n";
            return 0;
        }
        seenValues[currentValue] = i;
    }

    cout << "IMPOSSIBLE" << "\n";
    return 0;
}
