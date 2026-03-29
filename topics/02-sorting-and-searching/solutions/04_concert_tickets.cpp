// Problem: Concert Tickets
// Link: https://cses.fi/problemset/task/1091
//
// Approach:
// For each customer, find the most expensive ticket not exceeding their max price.
// Use a multiset of ticket prices. For each customer with max price p,
// use upper_bound(p) and step back to find the largest price <= p.
// If found, output and remove it. Otherwise output -1.
// Time: O((n + m) log n)

#include <iostream>
#include <set>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTickets, numCustomers;
    cin >> numTickets >> numCustomers;

    multiset<int> ticketPrices;
    for (int i = 0; i < numTickets; i++) {
        int price;
        cin >> price;
        ticketPrices.insert(price);
    }

    for (int i = 0; i < numCustomers; i++) {
        int maxPrice;
        cin >> maxPrice;

        // Find the best available ticket within budget
        auto it = ticketPrices.upper_bound(maxPrice);
        if (it == ticketPrices.begin()) {
            // No ticket is cheap enough
            cout << -1 << "\n";
        } else {
            --it;
            cout << *it << "\n";
            ticketPrices.erase(it);
        }
    }

    return 0;
}
