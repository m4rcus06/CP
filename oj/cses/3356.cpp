/**
 * author:      marcus06
 * created:     31-05-2026 16:16:44
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

struct SegmentTree {
    int n;
    vector <int> t;
    SegmentTree(int _n): n(_n) {
        t.resize(n << 2);
    }

    void update(int x, int lhs, int rhs, int i, int value) {
        if (lhs > i || rhs < i) return;
        if (lhs == rhs) {
            t[x] = value;
            return;
        }
        int mid = (lhs + rhs) >> 1;
        update(2 * x, lhs, mid, i, value);
        update(2 * x + 1, mid + 1, rhs, i, value);
        t[x] = max(t[2 * x], t[2 * x + 1]);
    }
    int query(int x, int lhs, int rhs, int l, int r) {
        if (lhs > r || rhs < l) return 0;
        if (lhs >= l && rhs <= r) return t[x];
        int mid = (lhs + rhs) >> 1;
        return max(query(2 * x, lhs, mid, l, r), query(2 * x + 1, mid + 1, rhs, l, r));
    }

    void update(int i, int value) {
        return update(1, 1, n, i, value);
    }
    int query(int l, int r) {
        return query(1, 1, n, l, r);
    }
};

void solve() {
    int n, q;
    cin >> n >> q;
    vector <int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector <array <int, 3>> queries;
    for (int i = 0; i < q; ++i) {
        int x, y, z;
        cin >> x >> y >> z;
        queries.push_back({x, y, z});
    }

    vector <int> vals; vals.reserve(n + q);
    for (auto x: a) vals.push_back(x);
    for (auto [x, y, z]: queries) {
        if (x == 1) vals.push_back(z);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    for (auto &x: a) x = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    for (auto &[x, y, z]: queries) {
        if (x == 1) z = lower_bound(vals.begin(), vals.end(), z) - vals.begin();
    }

    vector <int> pre(n + 1);
    vector <set <int>> pos(n + q);
    for (int i = 1; i <= n; ++i) {
        if (pos[a[i]].empty()) {
            pre[i] = 0;
        } else {
            pre[i] = *pos[a[i]].rbegin();
        }
        pos[a[i]].insert(i);
    }

    SegmentTree tree(n);
    for (int i = 1; i <= n; ++i) tree.update(i, pre[i]);

    for (auto [type, x, y]: queries) {
        if (type == 1) {
            int k = x, u = y;

            int cur_value = a[k];
            set <int>& curPos = pos[cur_value];
            auto it = curPos.find(k);
            assert(it != curPos.end());
            if (next(it) != curPos.end()) {
                pre[*next(it)] = (it == curPos.begin() ? 0 : *prev(it));
                tree.update(*next(it), pre[*next(it)]);
            }
            curPos.erase(k);

            int new_value = u;
            set <int>& nextPos = pos[new_value];
            if (nextPos.empty()) {
                nextPos.insert(k);
                pre[k] = 0;
                tree.update(k, pre[k]);
            } else {
                auto newIt = nextPos.insert(k).first;
                if (next(newIt) != nextPos.end()) {
                    pre[*next(newIt)] = k;
                    tree.update(*next(newIt), pre[*next(newIt)]);
                }
                pre[k] = (newIt == nextPos.begin() ? 0 : *prev(newIt));
                tree.update(k, pre[k]);
            }
            a[k] = new_value;
        } else {
            int l = x, r = y;
            cout << ((tree.query(l, r) < l) ? "YES" : "NO") << '\n';
        }
    }
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#endif

    int tt = 1;
    while (tt--) {
        solve();
    }

#ifdef LOCAL
    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
    std::cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n";
#endif
    return 0;
}