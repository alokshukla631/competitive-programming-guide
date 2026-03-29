// Problem: Repetitions
// Link: https://cses.fi/problemset/task/1069

#include <iostream>
#include <string>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string dnaSequence;
    cin >> dnaSequence;

    int longestRun = 1;
    int currentRun = 1;

    // scan left to right, tracking consecutive identical characters
    for (int i = 1; i < (int)dnaSequence.size(); i++) {
        if (dnaSequence[i] == dnaSequence[i - 1]) {
            currentRun++;
        } else {
            currentRun = 1;
        }
        longestRun = max(longestRun, currentRun);
    }

    cout << longestRun << "\n";

    return 0;
}
