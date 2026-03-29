// Problem: Movie Festival
// Link: https://cses.fi/problemset/task/1629
//
// Approach:
// Classic interval scheduling / activity selection problem.
// Sort movies by end time. Greedily pick the movie that ends earliest
// and doesn't overlap with the last picked movie.
// This greedy strategy is provably optimal.
// Time: O(n log n)

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numMovies;
    cin >> numMovies;

    vector<pair<int, int>> movies(numMovies);
    for (int i = 0; i < numMovies; i++) {
        cin >> movies[i].first >> movies[i].second;  // startTime, endTime
    }

    // Sort by end time so we always pick the earliest-finishing movie
    sort(movies.begin(), movies.end(), [](auto& movieA, auto& movieB) {
        return movieA.second < movieB.second;
    });

    // Greedily select non-overlapping movies
    int moviesWatched = 0, lastEndTime = 0;
    for (auto& [startTime, endTime] : movies) {
        if (startTime >= lastEndTime) {
            moviesWatched++;
            lastEndTime = endTime;
        }
    }

    cout << moviesWatched << "\n";
    return 0;
}
