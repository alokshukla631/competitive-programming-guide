// CSES: Palindrome Queries
// https://cses.fi/problemset/task/2420
// Support point updates on a string and answer queries asking whether
// a given substring is a palindrome.
//
// Approach: Polynomial hashing with Fenwick (BIT) trees.
// We maintain two Fenwick trees:
// - forwardTree: stores the forward polynomial hash contributions
// - reverseTree: stores the reverse polynomial hash contributions
//
// For polynomial hashing, each character at position i contributes:
//   forward: s[i] * base^i
//   reverse: s[i] * base^(n-1-i)
//
// To check if s[left..right] is a palindrome, we compare:
//   forward hash of s[left..right] (normalized) vs reverse hash of s[left..right] (normalized)
//
// Specifically:
//   forwardHash = sum of s[i]*base^i for i in [left, right]
//               = (prefix sum at right) - (prefix sum at left-1)
//   reverseHash = sum of s[i]*base^(n-1-i) for i in [left, right]
//
// To compare them, we normalize by dividing out the base offset:
//   forwardHash / base^left  should equal  reverseHash / base^(n-1-right)
// Equivalently, multiply to avoid division:
//   forwardHash * base^(n-1-right) == reverseHash * base^left

#include <iostream>
#include <vector>
#include <string>

using namespace std;

const long long HASH_MODULO = (1LL << 61) - 1;  // Mersenne prime for hashing
const long long HASH_BASE = 131;                  // base for polynomial hash

// Modular multiplication for mod (2^61 - 1) using 128-bit intermediates
long long modMul(long long a, long long b) {
    // Use unsigned 128-bit multiplication
    __uint128_t product = (__uint128_t)(unsigned long long)a * (unsigned long long)b;
    // Reduce mod (2^61 - 1): split into high and low 61-bit parts
    long long low = (long long)(product & (unsigned long long)HASH_MODULO);
    long long high = (long long)(product >> 61);
    long long result = low + high;
    if (result >= HASH_MODULO) result -= HASH_MODULO;
    return result;
}

long long modAdd(long long a, long long b) {
    long long result = a + b;
    if (result >= HASH_MODULO) result -= HASH_MODULO;
    return result;
}

long long modSub(long long a, long long b) {
    long long result = a - b;
    if (result < 0) result += HASH_MODULO;
    return result;
}

// Fenwick tree supporting point update and prefix sum queries
struct FenwickTree {
    int treeSize;
    vector<long long> tree;

    FenwickTree(int size) : treeSize(size), tree(size + 1, 0) {}

    void update(int position, long long delta) {
        // position is 1-indexed
        for (; position <= treeSize; position += position & (-position)) {
            tree[position] = modAdd(tree[position], delta);
        }
    }

    // Prefix sum query for positions [1, position]
    long long prefixSum(int position) {
        long long result = 0;
        for (; position > 0; position -= position & (-position)) {
            result = modAdd(result, tree[position]);
        }
        return result;
    }

    // Range sum query for positions [left, right] (1-indexed)
    long long rangeSum(int left, int right) {
        return modSub(prefixSum(right), prefixSum(left - 1));
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int stringLength, queryCount;
    cin >> stringLength >> queryCount;

    string text;
    cin >> text;

    // Precompute powers of the hash base: basePower[i] = HASH_BASE^i mod HASH_MODULO
    vector<long long> basePower(stringLength + 1);
    basePower[0] = 1;
    for (int i = 1; i <= stringLength; i++) {
        basePower[i] = modMul(basePower[i - 1], HASH_BASE);
    }

    // Forward tree: position i stores s[i-1] * base^(i-1) (using 1-indexed positions)
    // Reverse tree: position i stores s[i-1] * base^(n - i)   (using 1-indexed positions)
    FenwickTree forwardTree(stringLength);
    FenwickTree reverseTree(stringLength);

    // Initialize both trees with the original string
    for (int i = 0; i < stringLength; i++) {
        long long charValue = text[i] - 'a' + 1;
        // 1-indexed position is (i + 1)
        forwardTree.update(i + 1, modMul(charValue, basePower[i]));
        reverseTree.update(i + 1, modMul(charValue, basePower[stringLength - 1 - i]));
    }

    for (int q = 0; q < queryCount; q++) {
        int queryType;
        cin >> queryType;

        if (queryType == 1) {
            // Point update: change character at position to new character
            int position;
            char newChar;
            cin >> position >> newChar;

            // Remove old contribution and add new contribution
            long long oldValue = text[position - 1] - 'a' + 1;
            long long newValue = newChar - 'a' + 1;
            text[position - 1] = newChar;

            // Update forward tree: subtract old, add new
            long long forwardOld = modMul(oldValue, basePower[position - 1]);
            long long forwardNew = modMul(newValue, basePower[position - 1]);
            forwardTree.update(position, modSub(forwardNew, forwardOld));

            // Update reverse tree
            long long reverseOld = modMul(oldValue, basePower[stringLength - position]);
            long long reverseNew = modMul(newValue, basePower[stringLength - position]);
            reverseTree.update(position, modSub(reverseNew, reverseOld));

        } else {
            // Palindrome query: is text[left..right] a palindrome? (1-indexed)
            int leftPos, rightPos;
            cin >> leftPos >> rightPos;

            // Forward hash of s[leftPos..rightPos]:
            //   sum of s[i]*base^(i-1) for i in [leftPos, rightPos] (1-indexed)
            // Reverse hash of s[leftPos..rightPos]:
            //   sum of s[i]*base^(n-i) for i in [leftPos, rightPos]
            //
            // To compare: normalize so both represent the same polynomial direction.
            // forwardHash * base^(n - 1 - (rightPos - 1)) == reverseHash * base^(leftPos - 1)
            // i.e., forwardHash * base^(n - rightPos) == reverseHash * base^(leftPos - 1)

            long long forwardHash = forwardTree.rangeSum(leftPos, rightPos);
            long long reverseHash = reverseTree.rangeSum(leftPos, rightPos);

            long long leftSide = modMul(forwardHash, basePower[stringLength - rightPos]);
            long long rightSide = modMul(reverseHash, basePower[leftPos - 1]);

            cout << (leftSide == rightSide ? "YES" : "NO") << "\n";
        }
    }

    return 0;
}
