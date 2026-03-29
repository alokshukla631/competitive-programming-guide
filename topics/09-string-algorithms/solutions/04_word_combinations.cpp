// CSES: Word Combinations
// https://cses.fi/problemset/task/1731
// Given a string and a dictionary of words, count the number of ways
// to form the string by concatenating dictionary words (with repetition).
//
// Approach: Trie + DP
// - Insert all dictionary words into a trie.
// - dp[i] = number of ways to form the prefix s[0..i-1].
// - For each position i, walk through the trie matching characters s[i], s[i+1], ...
//   Whenever we reach a trie node that marks the end of a word (at position j),
//   add dp[i] to dp[j+1].
// - Answer is dp[textLength].

#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int MODULO = 1000000007;
const int ALPHABET_SIZE = 26;

struct TrieNode {
    int children[ALPHABET_SIZE];
    bool isEndOfWord;

    TrieNode() : isEndOfWord(false) {
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            children[i] = -1;
        }
    }
};

vector<TrieNode> trieNodes;

// Create a new trie node and return its index
int createNode() {
    trieNodes.push_back(TrieNode());
    return (int)trieNodes.size() - 1;
}

// Insert a word into the trie
void insertWord(const string &word) {
    int currentNode = 0;  // start at root
    for (char ch : word) {
        int charIndex = ch - 'a';
        if (trieNodes[currentNode].children[charIndex] == -1) {
            trieNodes[currentNode].children[charIndex] = createNode();
        }
        currentNode = trieNodes[currentNode].children[charIndex];
    }
    trieNodes[currentNode].isEndOfWord = true;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string text;
    cin >> text;

    int wordCount;
    cin >> wordCount;

    // Initialize trie with root node
    createNode();

    for (int i = 0; i < wordCount; i++) {
        string word;
        cin >> word;
        insertWord(word);
    }

    int textLength = text.size();

    // dp[i] = number of ways to form the prefix text[0..i-1]
    // dp[0] = 1 (empty string: one way)
    vector<long long> waysToBuild(textLength + 1, 0);
    waysToBuild[0] = 1;

    for (int startPos = 0; startPos < textLength; startPos++) {
        if (waysToBuild[startPos] == 0) continue;

        // Walk through the trie matching text[startPos..] character by character
        int currentNode = 0;
        for (int endPos = startPos; endPos < textLength; endPos++) {
            int charIndex = text[endPos] - 'a';
            if (trieNodes[currentNode].children[charIndex] == -1) {
                break;  // no further matches possible
            }
            currentNode = trieNodes[currentNode].children[charIndex];

            if (trieNodes[currentNode].isEndOfWord) {
                // Dictionary word matches text[startPos..endPos]
                waysToBuild[endPos + 1] = (waysToBuild[endPos + 1] + waysToBuild[startPos]) % MODULO;
            }
        }
    }

    cout << waysToBuild[textLength] << "\n";

    return 0;
}
