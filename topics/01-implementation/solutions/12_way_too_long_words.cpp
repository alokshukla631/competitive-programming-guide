// Problem: Way Too Long Words
// Link: https://codeforces.com/problemset/problem/71/A

#include <iostream>
#include <string>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int numWords;
    cin >> numWords;

    while (numWords--) {
        string word;
        cin >> word;

        int wordLength = (int)word.size();

        // abbreviate if longer than 10 characters: first + count + last
        if (wordLength > 10) {
            cout << word[0] << (wordLength - 2) << word.back() << "\n";
        } else {
            cout << word << "\n";
        }
    }

    return 0;
}
