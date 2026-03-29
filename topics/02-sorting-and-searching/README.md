# Topic 2: Sorting & Searching

## Table of Contents
- [Sorting in Competitive Programming](#sorting-in-competitive-programming)
- [Binary Search](#binary-search)
- [Two Pointers Technique](#two-pointers-technique)
- [Solved Problems](#solved-problems)
- [Practice Problems](#practice-problems)

---

## Sorting in Competitive Programming

In competitive programming, you almost never need to implement a sorting algorithm from scratch. The C++ Standard Library provides `std::sort()` which runs in **O(n log n)** time and is highly optimized. That is the only sorting you need.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> a = {5, 2, 8, 1, 9};

    sort(a.begin(), a.end());           // ascending: {1, 2, 5, 8, 9}
    sort(a.begin(), a.end(), greater<int>());  // descending: {9, 8, 5, 2, 1}

    // Sort pairs (sorts by first, then by second)
    vector<pair<int,int>> v = {{3,1}, {1,5}, {3,0}};
    sort(v.begin(), v.end());           // {{1,5}, {3,0}, {3,1}}

    // Custom comparator: sort by second element
    sort(v.begin(), v.end(), [](auto& a, auto& b) {
        return a.second < b.second;
    });
}
```

**Key things to know:**
- `sort()` is O(n log n) — fast enough for n up to ~10^6 or even 10^7.
- Sorting often simplifies problems dramatically. If the problem doesn't depend on original order, try sorting first.
- Use `stable_sort()` if you need equal elements to keep their original relative order.
- For counting distinct elements: sort the array and use `unique()`, or just insert into a `set`.

---

## Binary Search

Binary search is one of the most important techniques in competitive programming. The core idea is simple: if you have a sorted space and a yes/no condition that "flips" at some point, you can find that flip point in **O(log n)** time.

### Basic Binary Search on a Sorted Array

```cpp
// Find index of value x in sorted array a, or -1 if not found
int binary_search_manual(vector<int>& a, int x) {
    int lo = 0, hi = (int)a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == x) return mid;
        else if (a[mid] < x) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}
```

But in practice, use STL functions:
```cpp
// lower_bound: first element >= x
// upper_bound: first element > x
auto it = lower_bound(a.begin(), a.end(), x);
if (it != a.end() && *it == x) {
    cout << "Found at index " << (it - a.begin()) << endl;
}
```

### Binary Search on the Answer

This is a **crucial** pattern. Many problems ask "what is the minimum/maximum value such that some condition holds?" Instead of computing the answer directly, you binary search over possible answer values and check if each is feasible.

**Template:**
```cpp
// Find the minimum value x in [lo, hi] such that check(x) is true
// Assumes: check(lo) = false, ..., check(ans) = true, ..., check(hi) = true
long long lo = 0, hi = 1e18;
while (lo < hi) {
    long long mid = lo + (hi - lo) / 2;
    if (check(mid)) {
        hi = mid;       // mid might be the answer, search left
    } else {
        lo = mid + 1;   // mid is too small, search right
    }
}
// lo == hi == answer
```

**Example: Factory Machines problem.**
You have machines that take different times to make a product. You need t products. What's the minimum time?
- Binary search on the time T.
- For a given T, check: can we produce >= t products? (Sum up T / time_i for each machine.)
- If yes, try smaller T. If no, try larger T.

**When to use binary search on the answer:**
- The problem asks for a minimum or maximum value.
- You can efficiently check "is answer X feasible?"
- The feasibility is monotonic: if X works, then X+1 also works (or vice versa).

---

## Two Pointers Technique

Two pointers is a technique where you maintain two indices (usually `left` and `right`) that move through a sorted array or sequence. It often replaces an O(n^2) brute force with an O(n) solution.

### Pattern 1: Two pointers from both ends

Used for problems like "find two elements that sum to X" in a sorted array.

```cpp
// Two Sum in a sorted array
vector<int> a = {1, 3, 5, 7, 11};
int target = 12;
int left = 0, right = (int)a.size() - 1;
while (left < right) {
    int sum = a[left] + a[right];
    if (sum == target) {
        cout << left << " " << right << endl;  // found!
        break;
    } else if (sum < target) {
        left++;     // need a bigger sum
    } else {
        right--;    // need a smaller sum
    }
}
```

**Why it works:** If the sum is too small, moving `left` right increases it. If the sum is too big, moving `right` left decreases it. Since the array is sorted, we never miss the answer.

### Pattern 2: Sliding window

Used for problems like "find the longest subarray with all distinct elements" or "find the shortest subarray with sum >= X."

```cpp
// Longest subarray with all distinct elements
vector<int> a = {1, 2, 1, 3, 2, 4};
set<int> window;
int left = 0, ans = 0;
for (int right = 0; right < (int)a.size(); right++) {
    while (window.count(a[right])) {
        window.erase(a[left]);
        left++;
    }
    window.insert(a[right]);
    ans = max(ans, right - left + 1);
}
cout << ans << endl;  // 4 (subarray [1, 3, 2, 4])
```

### Pattern 3: Merging two sorted sequences

Used for matching/pairing elements from two sorted arrays.

```cpp
// Match applicants to apartments (like the Apartments problem)
sort(applicants.begin(), applicants.end());
sort(apartments.begin(), apartments.end());
int i = 0, j = 0, count = 0;
while (i < n && j < m) {
    if (abs(applicants[i] - apartments[j]) <= k) {
        count++; i++; j++;
    } else if (applicants[i] < apartments[j]) {
        i++;
    } else {
        j++;
    }
}
```

---

## Solved Problems

| # | Problem | Technique | Solution |
|---|---------|-----------|----------|
| 1 | [Distinct Numbers](https://cses.fi/problemset/task/1621) | Sort + unique / set | [01_distinct_numbers.cpp](solutions/01_distinct_numbers.cpp) |
| 2 | [Apartments](https://cses.fi/problemset/task/1084) | Sort + two pointers | [02_apartments.cpp](solutions/02_apartments.cpp) |
| 3 | [Ferris Wheel](https://cses.fi/problemset/task/1090) | Sort + two pointers (greedy pairing) | [03_ferris_wheel.cpp](solutions/03_ferris_wheel.cpp) |
| 4 | [Concert Tickets](https://cses.fi/problemset/task/1091) | Multiset + upper_bound | [04_concert_tickets.cpp](solutions/04_concert_tickets.cpp) |
| 5 | [Restaurant Customers](https://cses.fi/problemset/task/1619) | Event sweep (sort events) | [05_restaurant_customers.cpp](solutions/05_restaurant_customers.cpp) |
| 6 | [Movie Festival](https://cses.fi/problemset/task/1629) | Sort by end time + greedy | [06_movie_festival.cpp](solutions/06_movie_festival.cpp) |
| 7 | [Sum of Two Values](https://cses.fi/problemset/task/1640) | Sort with indices / hash map | [07_sum_of_two_values.cpp](solutions/07_sum_of_two_values.cpp) |
| 8 | [Maximum Subarray Sum](https://cses.fi/problemset/task/1643) | Kadane's algorithm | [08_maximum_subarray_sum.cpp](solutions/08_maximum_subarray_sum.cpp) |
| 9 | [Stick Lengths](https://cses.fi/problemset/task/1074) | Sort + median | [09_stick_lengths.cpp](solutions/09_stick_lengths.cpp) |
| 10 | [Playlist](https://cses.fi/problemset/task/1141) | Sliding window + set/map | [10_playlist.cpp](solutions/10_playlist.cpp) |
| 11 | [Factory Machines](https://cses.fi/problemset/task/1620) | Binary search on answer | [11_factory_machines.cpp](solutions/11_factory_machines.cpp) |
| 12 | [Array Division](https://cses.fi/problemset/task/1085) | Binary search on answer | [12_array_division.cpp](solutions/12_array_division.cpp) |

---

## Practice Problems

| # | Problem | Source | Link |
|---|---------|--------|------|
| 1 | Towers | CSES | [Link](https://cses.fi/problemset/task/1073) |
| 2 | Traffic Lights | CSES | [Link](https://cses.fi/problemset/task/1163) |
| 3 | Room Allocation | CSES | [Link](https://cses.fi/problemset/task/1164) |
| 4 | Missing Coin Sum | CSES | [Link](https://cses.fi/problemset/task/2183) |
| 5 | Collecting Numbers | CSES | [Link](https://cses.fi/problemset/task/2216) |
| 6 | Subarray Sums I | CSES | [Link](https://cses.fi/problemset/task/1660) |
| 7 | Subarray Sums II | CSES | [Link](https://cses.fi/problemset/task/1661) |
| 8 | Subarray Divisibility | CSES | [Link](https://cses.fi/problemset/task/1662) |
| 9 | Nested Ranges Counting | CSES | [Link](https://cses.fi/problemset/task/2169) |
| 10 | Favorite Sequence | Codeforces | [CF 1462A](https://codeforces.com/problemset/problem/1462/A) |
| 11 | Remove Smallest | Codeforces | [CF 1399A](https://codeforces.com/problemset/problem/1399/A) |
| 12 | Honest Coach | Codeforces | [CF 1360B](https://codeforces.com/problemset/problem/1360/B) |
| 13 | K-th Not Divisible | Codeforces | [CF 1352C](https://codeforces.com/problemset/problem/1352/C) |
| 14 | Interesting Drink | Codeforces | [CF 706B](https://codeforces.com/problemset/problem/706/B) |
| 15 | X-Sum | Codeforces | [CF 1676D](https://codeforces.com/problemset/problem/1676/D) |
| 16 | Longest Strike | Codeforces | [CF 1676F](https://codeforces.com/problemset/problem/1676/F) |
| 17 | Assigning to Nobody | Codeforces | [CF 1300](https://codeforces.com/problemset/problem/1300/A) |
| 18 | Dalton the Teacher | Codeforces | [CF 1855A](https://codeforces.com/problemset/problem/1855/A) |
| 19 | Alphabetical Strings | Codeforces | [CF 1547B](https://codeforces.com/problemset/problem/1547/B) |
| 20 | Most Similar Words | Codeforces | [CF 1676C](https://codeforces.com/problemset/problem/1676/C) |
| 21 | 1D Eraser | Codeforces | [CF 1873D](https://codeforces.com/problemset/problem/1873/D) |
| 22 | Hotelier | Codeforces | [CF 1200A](https://codeforces.com/problemset/problem/1200/A) |
