// Problem: Tasks and Deadlines (CSES 1630)
// Link: https://cses.fi/problemset/task/1630

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTasks;
    cin >> numTasks;

    // Each task has a duration and a deadline
    vector<pair<int, int>> tasks(numTasks);
    for (auto& [duration, deadline] : tasks)
        cin >> duration >> deadline;

    // Sort by duration ascending. Since total reward = sum(deadlines) - sum(finish times),
    // and sum(deadlines) is fixed, we just need to minimize the total finish time.
    // Shorter tasks first means less accumulated time added to future finish times.
    sort(tasks.begin(), tasks.end());

    long long totalReward = 0, currentFinishTime = 0;
    for (auto& [duration, deadline] : tasks) {
        currentFinishTime += duration;
        totalReward += deadline - currentFinishTime;
    }

    cout << totalReward << "\n";
    return 0;
}
