// Problem: Apartments
// Link: https://cses.fi/problemset/task/1084
//
// Approach:
// Sort both arrays (desired sizes and apartment sizes).
// Use two pointers: if the current apartment is within [desired-k, desired+k],
// match them and advance both. Otherwise advance the pointer with the smaller value.
// Time: O(n log n + m log m)

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numApplicants, numApartments, maxDifference;
    cin >> numApplicants >> numApartments >> maxDifference;

    vector<int> desiredSizes(numApplicants), apartmentSizes(numApartments);
    for (int i = 0; i < numApplicants; i++) cin >> desiredSizes[i];
    for (int i = 0; i < numApartments; i++) cin >> apartmentSizes[i];

    sort(desiredSizes.begin(), desiredSizes.end());
    sort(apartmentSizes.begin(), apartmentSizes.end());

    // Two pointers: try to match each applicant with a compatible apartment
    int applicantIdx = 0, apartmentIdx = 0, matchCount = 0;
    while (applicantIdx < numApplicants && apartmentIdx < numApartments) {
        if (abs(desiredSizes[applicantIdx] - apartmentSizes[apartmentIdx]) <= maxDifference) {
            // This apartment works for this applicant
            matchCount++;
            applicantIdx++;
            apartmentIdx++;
        } else if (desiredSizes[applicantIdx] < apartmentSizes[apartmentIdx]) {
            // Applicant wants something smaller, no apartment can satisfy them
            applicantIdx++;
        } else {
            // Apartment is too small, try the next one
            apartmentIdx++;
        }
    }

    cout << matchCount << "\n";
    return 0;
}
