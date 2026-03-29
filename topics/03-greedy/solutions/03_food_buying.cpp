// Problem: Food Buying (CF 1296B)
// Link: https://codeforces.com/problemset/problem/1296/B

#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTestCases;
    cin >> numTestCases;
    while (numTestCases--) {
        long long totalMoney;
        cin >> totalMoney;

        long long totalSpent = 0;
        // Each round, spend as much as possible in multiples of 10,
        // and receive 1 burle back for every 10 spent as cashback
        while (totalMoney >= 10) {
            long long spentThisRound = (totalMoney / 10) * 10;
            totalSpent += spentThisRound;
            long long cashbackAmount = totalMoney / 10;
            totalMoney = totalMoney % 10 + cashbackAmount;
        }
        // Spend whatever remains (less than 10, no cashback)
        totalSpent += totalMoney;

        cout << totalSpent << "\n";
    }
    return 0;
}
