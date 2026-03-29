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

        // the cell sits on layer k = max(row, col)
        long long layerNum = max(rowNum, colNum);
        long long cellValue;

        if (layerNum % 2 == 1) {
            // odd layer: values go down column k, then left along row k
            if (rowNum < colNum) {
                cellValue = (layerNum - 1) * (layerNum - 1) + rowNum;
            } else {
                cellValue = layerNum * layerNum - colNum + 1;
            }
        } else {
            // even layer: values go right along row k, then up column k
            if (rowNum > colNum) {
                cellValue = (layerNum - 1) * (layerNum - 1) + colNum;
            } else {
                cellValue = layerNum * layerNum - rowNum + 1;
            }
        }

        cout << cellValue << "\n";
    }

    return 0;
}
