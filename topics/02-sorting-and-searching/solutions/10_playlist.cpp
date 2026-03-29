// Problem: Playlist (Longest subarray with all distinct elements)
// Link: https://cses.fi/problemset/task/1141
//
// Approach:
// Sliding window with a hash map tracking last occurrence of each song.
// Expand rightPointer one step at a time. If the new song was already seen
// inside the current window, jump leftPointer past its previous occurrence.
// Time: O(n) expected with unordered_map

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numSongs;
    cin >> numSongs;

    vector<int> songIds(numSongs);
    for (int i = 0; i < numSongs; i++) cin >> songIds[i];

    // Track the last position where each song ID appeared
    unordered_map<int, int> lastPosition;
    int longestStreak = 0, leftPointer = 0;

    for (int rightPointer = 0; rightPointer < numSongs; rightPointer++) {
        int currentSong = songIds[rightPointer];

        // If this song appeared inside our current window, shrink from the left
        if (lastPosition.count(currentSong) && lastPosition[currentSong] >= leftPointer) {
            leftPointer = lastPosition[currentSong] + 1;
        }

        lastPosition[currentSong] = rightPointer;
        longestStreak = max(longestStreak, rightPointer - leftPointer + 1);
    }

    cout << longestStreak << "\n";
    return 0;
}
