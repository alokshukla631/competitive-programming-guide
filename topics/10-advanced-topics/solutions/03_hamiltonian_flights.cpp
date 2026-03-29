// CSES - Hamiltonian Flights
// https://cses.fi/problemset/task/1690
//
// Approach:
//   Count the number of Hamiltonian paths from city 1 to city n in a
//   directed graph with numCities <= 20 cities.
//
//   Classic bitmask DP. Let pathCount[visitedMask][currentCity] = number of
//   paths that visit exactly the set of cities in visitedMask and end at
//   currentCity.
//
//   Base case: pathCount[1 << 0][0] = 1 (start at city 0, which is city 1
//   in 1-indexed terms).
//
//   Transition: for each state (visitedMask, currentCity), try extending to
//   an unvisited neighbor nextCity:
//     pathCount[visitedMask | (1 << nextCity)][nextCity] += pathCount[visitedMask][currentCity]
//
//   Answer: pathCount[(1 << numCities) - 1][numCities - 1]
//   (all cities visited, ending at the last city).
//
// Time:  O(2^n * n^2)
// Space: O(2^n * n)

#include <iostream>
#include <vector>

using namespace std;

const int MODULO = 1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numCities, numFlights;
    cin >> numCities >> numFlights;

    // adjacency list: neighbors[city] = list of cities reachable from city
    vector<vector<int>> neighbors(numCities);
    for (int i = 0; i < numFlights; i++) {
        int fromCity, toCity;
        cin >> fromCity >> toCity;
        // convert to 0-indexed
        fromCity--;
        toCity--;
        neighbors[fromCity].push_back(toCity);
    }

    // pathCount[visitedMask][currentCity] = number of Hamiltonian paths
    // visiting exactly the cities in visitedMask and ending at currentCity
    int fullMask = (1 << numCities) - 1;
    vector<vector<long long>> pathCount(1 << numCities, vector<long long>(numCities, 0));

    // base case: start at city 0 with only city 0 visited (bitmask = 1)
    pathCount[1][0] = 1;

    for (int visitedMask = 1; visitedMask <= fullMask; visitedMask++) {
        for (int currentCity = 0; currentCity < numCities; currentCity++) {
            if (pathCount[visitedMask][currentCity] == 0) continue;
            // currentCity must be in the visited set
            if (!(visitedMask & (1 << currentCity))) continue;

            for (int nextCity : neighbors[currentCity]) {
                // skip if nextCity is already visited
                if (visitedMask & (1 << nextCity)) continue;

                // pruning: only visit the destination city (numCities-1) when
                // all other cities have been visited, i.e., the mask after
                // adding nextCity should be the full mask
                if (nextCity == numCities - 1 && visitedMask != (fullMask - (1 << (numCities - 1)))) {
                    continue;
                }

                int newMask = visitedMask | (1 << nextCity);
                pathCount[newMask][nextCity] = (pathCount[newMask][nextCity] + pathCount[visitedMask][currentCity]) % MODULO;
            }
        }
    }

    // answer: all cities visited, ending at the last city
    cout << pathCount[fullMask][numCities - 1] << "\n";
    return 0;
}
