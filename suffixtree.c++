#include <bits/stdc++.h>
using namespace std;

struct Node {
    map<char, Node*> child;
    bool isEnd;

    Node() {
        isEnd = false;
    }
};

class SuffixTree {
public:
    Node* root;

    SuffixTree() {
        root = new Node();
    }

    void insert(string s) {
        Node* cur = root;

        for (char c : s) {
            if (!cur->child.count(c)) {
                cur->child[c] = new Node();
            }
            cur = cur->child[c];
        }

        cur->isEnd = true;
    }

    void build(string s) {
        for (int i = 0; i < s.size(); i++) {
            insert(s.substr(i)); 
        }
    }

    bool search(string pat) {
        Node* cur = root;

        for (char c : pat) {
            if (!cur->child.count(c))
                return false;
            cur = cur->child[c];
        }

        return true;
    }
};

int main() {
    string s = "banana";

    SuffixTree st;
    st.build(s);

    cout << st.search("ana") << endl;  
    cout << st.search("nana") << endl;  
    cout << st.search("apple") << endl;
    return 0;
}