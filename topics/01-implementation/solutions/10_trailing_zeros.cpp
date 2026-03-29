// Problem: Trailing Zeros
// Link: https://cses.fi/problemset/task/1618

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int factorialNum;
    cin >> factorialNum;

    // count factors of 5 in n! since there are always more factors of 2
    long long trailingZeros = 0;
    long long powerOfFive = 5;
    while (powerOfFive <= factorialNum) {
        trailingZeros += factorialNum / powerOfFive;
        powerOfFive *= 5;
    }

    cout << trailingZeros << "\n";

    return 0;
}
