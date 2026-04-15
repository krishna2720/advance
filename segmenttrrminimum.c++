#include <bits/stdc++.h>
using namespace std;

class SegmentTree {
    vector<int> tree;
    int n;

public:
    SegmentTree(vector<int>& arr) {
        n = arr.size();
        tree.resize(4 * n);
        build(arr, 0, 0, n - 1);
    }

    void build(vector<int>& arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
        } else {
            int mid = (start + end) / 2;
            build(arr, 2 * node + 1, start, mid);
            build(arr, 2 * node + 2, mid + 1, end);
            tree[node] = min(tree[2 * node + 1], tree[2 * node + 2]);
        }
    }

    int query(int node, int start, int end, int l, int r) {
        if (r < start || end < l)
            return INT_MAX;

        if (l <= start && end <= r)
            return tree[node];

        int mid = (start + end) / 2;
        int left = query(2 * node + 1, start, mid, l, r);
        int right = query(2 * node + 2, mid + 1, end, l, r);

        return min(left, right);
    }

    void update(int node, int start, int end, int idx, int val) {
        if (start == end) {
            tree[node] = val;
        } else {
            int mid = (start + end) / 2;

            if (idx <= mid)
                update(2 * node + 1, start, mid, idx, val);
            else
                update(2 * node + 2, mid + 1, end, idx, val);

            tree[node] = min(tree[2 * node + 1], tree[2 * node + 2]);
        }
    }
};

int main() {
    vector<int> arr = {2, 5, 1, 4, 9, 3};

    SegmentTree st(arr);

    cout << "Min in range [1, 4]: "
         << st.query(0, 0, arr.size() - 1, 1, 4) << endl;

    st.update(0, 0, arr.size() - 1, 2, 6);

    cout << "After update, Min in range [1, 4]: "
         << st.query(0, 0, arr.size() - 1, 1, 4) << endl;

    return 0;
}