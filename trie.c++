#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* child[26];
    bool isEnd;

    TrieNode() {
        isEnd = false;
        for (int i = 0; i < 26; i++)
            child[i] = NULL;
    }
};

class Trie {
public:
    TrieNode* root;

    Trie() {
        root = new TrieNode();
    }

    // INSERT a word
    void insert(string word) {
        TrieNode* node = root;

        for (char c : word) {
            int idx = c - 'a';

            if (node->child[idx] == NULL)
                node->child[idx] = new TrieNode();

            node = node->child[idx];
        }

        node->isEnd = true;
    }

    // SEARCH full word
    bool search(string word) {
        TrieNode* node = root;

        for (char c : word) {
            int idx = c - 'a';

            if (node->child[idx] == NULL)
                return false;

            node = node->child[idx];
        }

        return node->isEnd;
    }

    // CHECK prefix
    bool startsWith(string prefix) {
        TrieNode* node = root;

        for (char c : prefix) {
            int idx = c - 'a';

            if (node->child[idx] == NULL)
                return false;

            node = node->child[idx];
        }

        return true;
    }
};

int main() {
    Trie trie;

    // Insert words
    trie.insert("cat");
    trie.insert("car");
    trie.insert("dog");
    trie.insert("door");

    // Search tests
    cout << trie.search("cat") << endl;      // 1 (true)
    cout << trie.search("ca") << endl;       // 0 (false)
    cout << trie.search("car") << endl;      // 1 (true)
    cout << trie.search("dog") << endl;      // 1 (true)

    // Prefix tests
    cout << trie.startsWith("ca") << endl;    // 1 (true)
    cout << trie.startsWith("do") << endl;    // 1 (true)
    cout << trie.startsWith("z") << endl;     // 0 (false)

    return 0;
}