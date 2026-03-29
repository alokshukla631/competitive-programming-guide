// Problem: Two Arrays And Swaps (CF 1353B)
// Link: https://codeforces.com/problemset/problem/1353/B

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTestCases;
    cin >> numTestCases;
    while (numTestCases--) {
        int arraySize, maxSwaps;
        cin >> arraySize >> maxSwaps;

        vector<int> arrayA(arraySize), arrayB(arraySize);
        for (int& value : arrayA) cin >> value;
        for (int& value : arrayB) cin >> value;

        // Sort A ascending so smallest elements are at the front,
        // and B descending so largest elements are at the front
        sort(arrayA.begin(), arrayA.end());
        sort(arrayB.begin(), arrayB.end(), greater<int>());

        // Greedily swap the smallest of A with the largest of B,
        // but only when B's element is actually bigger
        for (int i = 0; i < maxSwaps; i++) {
            if (arrayB[i] > arrayA[i])
                swap(arrayA[i], arrayB[i]);
            else
                break;
        }

        // Compute the maximized sum of A
        long long sumA = 0;
        for (int value : arrayA) sumA += value;
        cout << sumA << "\n";
    }
    return 0;
}
