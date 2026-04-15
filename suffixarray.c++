#include <bits/stdc++.h>
using namespace std;

class SuffixArray {
public:
    string s;
    int n;
    vector<int> sa, rank, temp;

    SuffixArray(string str) {
        s = str + "$";   // terminal symbol
        n = s.size();

        sa.resize(n);
        rank.resize(n);
        temp.resize(n);

        buildSA();
    }

    void buildSA() {
        // initial ranking
        for (int i = 0; i < n; i++) {
            sa[i] = i;
            rank[i] = s[i];
        }

        for (int k = 1; k < n; k <<= 1) {

            auto cmp = [&](int i, int j) {
                if (rank[i] != rank[j])
                    return rank[i] < rank[j];

                int ri = (i + k < n) ? rank[i + k] : -1;
                int rj = (j + k < n) ? rank[j + k] : -1;

                return ri < rj;
            };

            sort(sa.begin(), sa.end(), cmp);

            temp[sa[0]] = 0;

            for (int i = 1; i < n; i++) {
                temp[sa[i]] = temp[sa[i - 1]] +
                              cmp(sa[i - 1], sa[i]);
            }

            rank = temp;
        }
    }

    // Pattern search using binary search
    bool search(string pat) {
        int l = 0, r = n - 1;

        while (l <= r) {
            int mid = (l + r) / 2;

            string sub = s.substr(sa[mid], pat.size());

            if (sub == pat)
                return true;
            else if (sub < pat)
                l = mid + 1;
            else
                r = mid - 1;
        }

        return false;
    }

    // LCP array (simple O(n^2))
    vector<int> buildLCP() {
        vector<int> lcp(n, 0);

        for (int i = 1; i < n; i++) {
            int x = sa[i], y = sa[i - 1];
            int len = 0;

            while (x + len < n && y + len < n &&
                   s[x + len] == s[y + len]) {
                len++;
            }

            lcp[i] = len;
        }

        return lcp;
    }

    void printSA() {
        cout << "Suffix Array:\n";
        for (int i = 0; i < n; i++) {
            cout << sa[i] << " -> " << s.substr(sa[i]) << "\n";
        }
    }
};

int main() {
    string s = "banana";

    SuffixArray obj(s);

    obj.printSA();

    string pat = "nan";

    cout << "\nPattern Search: ";
    if (obj.search(pat))
        cout << "Found\n";
    else
        cout << "Not Found\n";

    vector<int> lcp = obj.buildLCP();

    cout << "\nLCP Array:\n";
    for (int i = 0; i < lcp.size(); i++)
        cout << lcp[i] << " ";

    cout << "\n";

    return 0;
}