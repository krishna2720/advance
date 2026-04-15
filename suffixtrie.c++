#include <bits/stdc++.h>
using namespace std;

struct Node {
    Node* child[26];
    bool isEnd;

    Node() {
        isEnd = false;
        for (int i = 0; i < 26; i++)
            child[i] = NULL;
    }
};

class SuffixTrie {
public:
    Node* root;

    SuffixTrie() {
        root = new Node();
    }

    void insert(string s) {
        Node* node = root;

        for (char c : s) {
            int idx = c - 'a';

            if (node->child[idx] == NULL)
                node->child[idx] = new Node();

            node = node->child[idx];
        }

        node->isEnd = true;
    }

    void build(string s) {
        for (int i = 0; i < s.size(); i++) {
            insert(s.substr(i));
        }
    }

    bool search(string pattern) {
        Node* node = root;

        for (char c : pattern) {
            int idx = c - 'a';

            if (node->child[idx] == NULL)
                return false;

            node = node->child[idx];
        }

        return true; 
    }
};

int main() {
    string s = "banana";

    SuffixTrie st;
    st.build(s);

    cout << st.search("ana") << endl;  
    cout << st.search("nana") << endl; 
    cout << st.search("apple") << endl;

    return 0;
}