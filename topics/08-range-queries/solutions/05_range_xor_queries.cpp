/*
 * CSES - Range Xor Queries
 * https://cses.fi/problemset/task/1650
 *
 * Approach: Prefix XOR
 * Just like prefix sums work for addition, prefix XOR works for XOR.
 * prefixXor[i] = a[1] ^ a[2] ^ ... ^ a[i].
 * For a query (left, right):
 *   answer = prefixXor[right] ^ prefixXor[left - 1]
 * This works because XOR is its own inverse: x ^ x = 0.
 * O(n) build time, O(1) per query.
 */

#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numElements, numQueries;
    cin >> numElements >> numQueries;

    // prefixXor[i] = XOR of all elements from index 1 to i
    vector<int> prefixXor(numElements + 1, 0);
    for (int i = 1; i <= numElements; i++) {
        int value;
        cin >> value;
        prefixXor[i] = prefixXor[i - 1] ^ value;
    }

    // Answer each query using the prefix XOR identity:
    // xor(left..right) = prefixXor[right] ^ prefixXor[left - 1]
    while (numQueries--) {
        int left, right;
        cin >> left >> right;
        cout << (prefixXor[right] ^ prefixXor[left - 1]) << "\n";
    }

    return 0;
}
