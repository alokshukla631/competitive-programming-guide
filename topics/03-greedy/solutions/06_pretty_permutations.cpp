// Problem: Pretty Permutations (CF 1541A)
// Link: https://codeforces.com/problemset/problem/1541/A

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
        int permSize;
        cin >> permSize;

        // Start with the identity permutation [1, 2, ..., n]
        vector<int> permutation(permSize + 1);
        for (int i = 1; i <= permSize; i++) permutation[i] = i;

        if (permSize % 2 == 0) {
            // Even case: swap adjacent pairs (1,2), (3,4), (5,6), ...
            // This gives minimum total displacement since each element moves by 1
            for (int i = 1; i <= permSize; i += 2)
                swap(permutation[i], permutation[i + 1]);
        } else {
            // Odd case: swap pairs for the first n-3 elements
            for (int i = 1; i <= permSize - 3; i += 2)
                swap(permutation[i], permutation[i + 1]);
            // Handle the last 3 elements with a 3-cycle so no element stays in place
            permutation[permSize - 2] = permSize - 1;
            permutation[permSize - 1] = permSize;
            permutation[permSize] = permSize - 2;
        }

        for (int i = 1; i <= permSize; i++)
            cout << permutation[i] << " \n"[i == permSize];
    }
    return 0;
}
