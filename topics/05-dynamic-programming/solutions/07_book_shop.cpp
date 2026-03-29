/*
 * Problem: Book Shop
 * Source:  CSES - https://cses.fi/problemset/task/1158
 *
 * Task:    Given n books each with a price and page count, and a budget x,
 *          maximize the total pages you can buy. Each book can be bought
 *          at most once. (Classic 0/1 Knapsack.)
 *
 * Approach:
 *   State:      maxPages[w] = max pages achievable with budget w
 *   Transition: for each book i with price bookPrice[i] and pages bookPages[i]:
 *               maxPages[w] = max(maxPages[w], maxPages[w - bookPrice[i]] + bookPages[i])
 *               (iterate w from budget down to bookPrice[i] for 0/1 knapsack)
 *   Base case:  maxPages[0] = 0
 *
 * Time:  O(numBooks * budget)
 * Space: O(budget)
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numBooks, budget;
    cin >> numBooks >> budget;

    vector<int> bookPrice(numBooks), bookPages(numBooks);
    for (int &price : bookPrice) cin >> price;
    for (int &pages : bookPages) cin >> pages;

    // maxPages[w] = best total page count achievable within budget w
    vector<int> maxPages(budget + 1, 0);

    for (int i = 0; i < numBooks; i++) {
        // Process in reverse to avoid using same book twice (0/1 knapsack)
        for (int w = budget; w >= bookPrice[i]; w--) {
            maxPages[w] = max(maxPages[w], maxPages[w - bookPrice[i]] + bookPages[i]);
        }
    }

    cout << maxPages[budget] << "\n";
    return 0;
}
