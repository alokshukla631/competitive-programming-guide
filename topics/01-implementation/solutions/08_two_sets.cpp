// Problem: Two Sets
// Link: https://cses.fi/problemset/task/1092

#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long long numElements;
    cin >> numElements;

    long long totalSum = numElements * (numElements + 1) / 2;

    // two equal-sum sets only exist if total sum is even
    if (totalSum % 2 != 0) {
        cout << "NO" << "\n";
        return 0;
    }

    cout << "YES" << "\n";

    // greedily assign numbers from largest to smallest into set1
    // until set1 reaches exactly half the total
    long long targetSum = totalSum / 2;
    vector<int> firstSet, secondSet;

    for (long long i = numElements; i >= 1; i--) {
        if (targetSum >= i) {
            firstSet.push_back(i);
            targetSum -= i;
        } else {
            secondSet.push_back(i);
        }
    }

    cout << firstSet.size() << "\n";
    for (int val : firstSet) cout << val << ' ';
    cout << "\n";

    cout << secondSet.size() << "\n";
    for (int val : secondSet) cout << val << ' ';
    cout << "\n";

    return 0;
}
