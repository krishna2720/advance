#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

const int MAX_LEVEL = 4; // Maximum layers kitni hongi
const float P = 0.5;    // Coin flip probability

struct Node {
    int key;
    vector<Node*> forward; // Har level ke liye pointers
    Node(int k, int level) : key(k), forward(level + 1, nullptr) {}
};

class SkipList {
    int level;
    Node* head;

public:
    SkipList() {
        level = 0;
        head = new Node(-1, MAX_LEVEL); // Sentinel node
    }

    int randomLevel() {
        int lvl = 0;
        while ((float)rand() / RAND_MAX < P && lvl < MAX_LEVEL) lvl++;
        return lvl;
    }

    void insert(int key) {
        vector<Node*> update(MAX_LEVEL + 1, nullptr);
        Node* curr = head;

        for (int i = level; i >= 0; i--) {
            while (curr->forward[i] && curr->forward[i]->key < key)
                curr = curr->forward[i];
            update[i] = curr;
        }

        int rlevel = randomLevel();
        if (rlevel > level) {
            for (int i = level + 1; i <= rlevel; i++) update[i] = head;
            level = rlevel;
        }

        Node* n = new Node(key, rlevel);
        for (int i = 0; i <= rlevel; i++) {
            n->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = n;
        }
    }

    void display() {
        for (int i = 0; i <= level; i++) {
            Node* node = head->forward[i];
            cout << "Level " << i << ": ";
            while (node) {
                cout << node->key << " ";
                node = node->forward[i];
            }
            cout << endl;
        }
    }
};

int main() {
    srand((unsigned)time(0));
    SkipList sl;

    sl.insert(3);
    sl.insert(6);
    sl.insert(7);
    sl.insert(9);
    sl.insert(12);
    sl.insert(19);

    sl.display();
    return 0;
}
