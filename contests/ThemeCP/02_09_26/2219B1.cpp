/**
 * author:      marcus06
 * created:     02-09-2026 16:14:37
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

#ifdef LOCAL
#include </home/marcus06/CP/Library/debug.h>
#else
#define debug(...)
#endif

using i64 = long long;
using u64 = unsigned long long;

template <typename T>
class fenwick_tree {
    int n;
    int LOG;
    vector <T> t;
public:
    fenwick_tree() {}
    fenwick_tree(int _n): n(_n), LOG(__lg(n)), t(n + 5) {}
    void update(int u, T x) {
        for (; u <= n; u += u & -u) t[u] += x;
    }
    T query(int u) {
        T res{};
        for (; u > 0; u -= u & -u) res += t[u];
        return res;
    }
    int kth(int K) {
        int pos = 0, sum = 0;
        for (int i = LOG; i >= 0; --i) {
            if (pos + (1 << i) <= n && sum + t[pos + (1 << i)] < K) {
                sum += t[pos += (1 << i)];
            }
        }
        return pos + 1;
    }
};

int ask(const vector <int> &indices) {
    cout << "? " << siz(indices) << " ";
    for (auto idx: indices) cout << idx << " ";
    cout << endl;

    int res;
    cin >> res;
    return res;
}

int find_first(int n) {
    int l = 1, r = 2 * n + 2;
    while (r - l > 1) {
        int mid = (l + r) / 2;
        
        vector <int> v;
        for (int i = mid; i <= 2 * n + 1; ++i) v.push_back(i);

        if (ask(v) % 2 != (2 * n + 1 - mid + 1) % 2) {
            l = mid;
        } else {
            r = mid;
        }
    }
    return l;
}

int find_last(int n) {
    int l = 0, r = 2 * n + 1;
    while (r - l > 1) {
        int mid = (l + r) / 2;

        vector <int> v;
        for (int i = 1; i <= mid; ++i) v.push_back(i);

        if (ask(v) % 2 != mid % 2) {
            r = mid;
        } else {
            l = mid;
        }
    }
    return r;
}

void solve() {
    int n;
    cin >> n;

    int first_occ = find_first(n);
    int last_occ = find_last(n);

    int l = first_occ - 1, r = last_occ - 1;
    while (r - l > 1) {
        int mid = (l + r) >> 1;

        vector <int> v;
        for (int i = first_occ; i <= mid; ++i) v.push_back(i);
        v.push_back(last_occ);

        if (ask(v) % 2 != siz(v) % 2) {
            r = mid;
        } else {
            l = mid;
        }
    }

    cout << "! " << first_occ << ' ' << r << ' ' << last_occ << endl;
}

int main() {
    //cin.tie(0)->sync_with_stdio(0);

    int tt = 1;
    cin >> tt;
    while (tt--) {
        solve();
    }

    return 0;
}