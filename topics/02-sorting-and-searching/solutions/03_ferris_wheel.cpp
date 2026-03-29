// Problem: Ferris Wheel
// Link: https://cses.fi/problemset/task/1090
//
// Approach:
// Each gondola holds at most 2 children with combined weight <= maxWeight.
// Greedy: sort weights, then try to pair the lightest with the heaviest.
// If they fit, pair them. Otherwise the heaviest rides alone.
// Time: O(n log n)

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numChildren, maxWeight;
    cin >> numChildren >> maxWeight;

    vector<int> weights(numChildren);
    for (int i = 0; i < numChildren; i++) cin >> weights[i];

    sort(weights.begin(), weights.end());

    // Two pointers from both ends, greedily pairing lightest with heaviest
    int leftPointer = 0, rightPointer = numChildren - 1, gondolaCount = 0;
    while (leftPointer <= rightPointer) {
        if (leftPointer < rightPointer && weights[leftPointer] + weights[rightPointer] <= maxWeight) {
            // Pair the lightest and heaviest together
            leftPointer++;
            rightPointer--;
        } else {
            // Heaviest child rides alone
            rightPointer--;
        }
        gondolaCount++;
    }

    cout << gondolaCount << "\n";
    return 0;
}
