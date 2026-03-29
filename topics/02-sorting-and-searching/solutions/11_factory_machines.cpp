// Problem: Factory Machines
// Link: https://cses.fi/problemset/task/1620
//
// Approach:
// Binary search on the answer (total time allowed).
// For a given time T, machine i produces floor(T / machineTime[i]) products.
// Sum across all machines. If total >= targetProducts, T is enough.
// We want the minimum T that produces at least targetProducts items.
//
// Search range: lo = 1, hi = targetProducts * fastestMachine
// Time: O(n log(targetProducts * minTime))

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numMachines;
    long long targetProducts;
    cin >> numMachines >> targetProducts;

    vector<long long> machineTime(numMachines);
    for (int i = 0; i < numMachines; i++) cin >> machineTime[i];

    long long lowerBound = 1;
    long long upperBound = targetProducts * *min_element(machineTime.begin(), machineTime.end());

    while (lowerBound < upperBound) {
        long long midTime = lowerBound + (upperBound - lowerBound) / 2;

        // Count how many products all machines can make in midTime
        long long totalProducts = 0;
        for (int i = 0; i < numMachines; i++) {
            totalProducts += midTime / machineTime[i];
            if (totalProducts >= targetProducts) break;  // early exit to avoid overflow
        }

        if (totalProducts >= targetProducts) {
            upperBound = midTime;
        } else {
            lowerBound = midTime + 1;
        }
    }

    cout << lowerBound << "\n";
    return 0;
}
