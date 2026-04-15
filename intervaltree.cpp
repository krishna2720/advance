#include <iostream>
#include <algorithm>
using namespace std;

// Interval structure
struct Interval { int low, high; };

// Node structure
struct Node {
    Interval i;
    int max;
    Node *left, *right;
    Node(Interval i) : i(i), max(i.high), left(nullptr), right(nullptr) {}
};

// Insert a new interval, updating the max value
Node* insert(Node* root, Interval i) {
    if (!root) return new Node(i);
    if (i.low < root->i.low) root->left = insert(root->left, i);
    else root->right = insert(root->right, i);
    if (root->max < i.high) root->max = i.high;
    return root;
}

// Function to find an overlapping interval
Interval* overlapSearch(Node* root, Interval i) {
    if (!root) return nullptr;
    if (root->i.low <= i.high && i.low <= root->i.high) return &(root->i);
    if (root->left && root->left->max >= i.low) return overlapSearch(root->left, i);
    return overlapSearch(root->right, i);
}

int main() {
    Interval ints[] = {{15, 20}, {10, 30}, {17, 19}};
    Node *root = nullptr;
    for (auto& interval : ints) root = insert(root, interval);
    
    Interval x = {6, 7};
    Interval *res = overlapSearch(root, x);
    if (res) cout << "Overlap: [" << res->low << ", " << res->high << "]\n";
    else cout << "No Overlap\n";
    return 0;
}
