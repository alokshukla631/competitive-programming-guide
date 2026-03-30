// Problem: Number Spiral
// Link: https://cses.fi/problemset/task/1071

#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numTestCases;
    cin >> numTestCases;

    while (numTestCases--) {
        long long rowNum, colNum;
        cin >> rowNum >> colNum;

        long long cellValue;

        if (colNum > rowNum) {
            if (colNum % 2 == 0) {
                cellValue  = (colNum - 1) * (colNum - 1) + rowNum;
            } else {
                cellValue = colNum * colNum - rowNum + 1;
            }
        } else {
            if (rowNum % 2 == 0) {
                cellValue = rowNum * rowNum - colNum + 1;
            } else {
                cellValue = (rowNum - 1) * (rowNum - 1) + colNum;
            }
        }

        cout << cellValue << "\n";
    }

    return 0;
}
