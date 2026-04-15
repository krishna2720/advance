
#include <bits/stdc++.h>
using namespace std;

const int MAX = 100000;
int tree[4 * MAX];
int arr[MAX];

void build(int node, int start, int end) {
    if (start == end) {
        tree[node] = arr[start];
    } else {
        int mid = (start + end) / 2;
        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);
        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
    }
}

int query(int node, int start, int end, int L, int R) {
    if (R < start || end < L)
        return INT_MIN;

    if (L <= start && end <= R)
        return tree[node]; 

    int mid = (start + end) / 2;
    int left = query(2 * node, start, mid, L, R);
    int right = query(2 * node + 1, mid + 1, end, L, R);

    return max(left, right);
}

void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        arr[idx] = val;
        tree[node] = val;
    } else {
        int mid = (start + end) / 2;

        if (idx <= mid)
            update(2 * node, start, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, end, idx, val);

        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
    }
}

int main() {
    int n = 6;
    arr[0] = 2;
    arr[1] = 5;
    arr[2] = 1;
    arr[3] = 4;
    arr[4] = 9;
    arr[5] = 3;

    build(1, 0, n - 1);

    cout << "Max in range [1,4]: " 
         << query(1, 0, n - 1, 1, 4) << endl;

    update(1, 0, n - 1, 2, 10);

    cout << "After update, Max in range [1,4]: " 
         << query(1, 0, n - 1, 1, 4) << endl;

    return 0;
}