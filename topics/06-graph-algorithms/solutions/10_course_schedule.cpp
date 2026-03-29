/*
 * Problem: Course Schedule
 * Link: https://cses.fi/problemset/task/1679
 *
 * Approach:
 * - Classic topological sort using Kahn's algorithm (BFS-based).
 * - Compute in-degree for each node.
 * - Start with all nodes having in-degree 0.
 * - Process nodes, decrement in-degree of neighbors.
 * - If we process fewer than N nodes, there's a cycle (IMPOSSIBLE).
 *
 * Time: O(N + M)
 */

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numCourses, numPrerequisites;
    cin >> numCourses >> numPrerequisites;

    vector<vector<int>> adjacencyList(numCourses + 1);
    vector<int> inDegree(numCourses + 1, 0);

    for (int i = 0; i < numPrerequisites; i++) {
        int courseA, courseB;
        cin >> courseA >> courseB;
        adjacencyList[courseA].push_back(courseB);
        inDegree[courseB]++;
    }

    // Initialize queue with all courses that have no prerequisites
    queue<int> readyQueue;
    for (int i = 1; i <= numCourses; i++)
        if (inDegree[i] == 0)
            readyQueue.push(i);

    vector<int> topologicalOrder;
    while (!readyQueue.empty()) {
        int currentCourse = readyQueue.front();
        readyQueue.pop();
        topologicalOrder.push_back(currentCourse);

        // Removing this course may unlock dependent courses
        for (int dependentCourse : adjacencyList[currentCourse]) {
            if (--inDegree[dependentCourse] == 0)
                readyQueue.push(dependentCourse);
        }
    }

    if ((int)topologicalOrder.size() < numCourses) {
        // Could not process all courses -- a cycle exists
        cout << "IMPOSSIBLE\n";
    } else {
        for (int i = 0; i < numCourses; i++)
            cout << topologicalOrder[i] << " \n"[i == numCourses - 1];
    }

    return 0;
}
