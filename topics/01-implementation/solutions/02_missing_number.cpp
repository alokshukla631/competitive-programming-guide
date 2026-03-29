// Problem: Missing Number
// Link: https://cses.fi/problemset/task/1083

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long long numElements;
    cin >> numElements;

    // the expected sum of 1 to n using the formula
    long long expectedSum = numElements * (numElements + 1) / 2;
    long long actualSum = 0;

    // read all n-1 numbers and accumulate their sum
    for (int i = 0; i < numElements - 1; i++) {
        long long currentNumber;
        cin >> currentNumber;
        actualSum += currentNumber;
    }

    // the missing number is the difference
    cout << expectedSum - actualSum << "\n";

    return 0;
}
