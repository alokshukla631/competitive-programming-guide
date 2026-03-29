// Problem: Restaurant Customers
// Link: https://cses.fi/problemset/task/1619
//
// Approach:
// Line sweep technique. Create +1 events at arrival and -1 events at departure.
// Sort all events by time, sweep through while tracking the running count.
// The maximum running count is the answer.
// Time: O(n log n)

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numCustomers;
    cin >> numCustomers;

    vector<pair<int, int>> events;
    for (int i = 0; i < numCustomers; i++) {
        int arrivalTime, departureTime;
        cin >> arrivalTime >> departureTime;
        events.push_back({arrivalTime, +1});
        events.push_back({departureTime, -1});
    }

    // Sort by time; departures naturally sort before arrivals at same time
    // since -1 < +1, but the problem guarantees all times are distinct
    sort(events.begin(), events.end());

    int currentCount = 0, maxCustomers = 0;
    for (auto& [timePoint, delta] : events) {
        currentCount += delta;
        maxCustomers = max(maxCustomers, currentCount);
    }

    cout << maxCustomers << "\n";
    return 0;
}
