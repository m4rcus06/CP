/**
 * author:      marcus06
 * created:     22-12-2026 22:46:42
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

struct SegmentTree {
    int n;
    vector <int> info;

    SegmentTree(int _n): n(_n) {
        info.resize(n << 2, 1E9);
    }

    void update(int x, int lt, int rt, int i, int v) {
        if (lt > i || rt < i) return;
        if (lt == rt) {
            info[x] = min(info[x], v);
            return;
        }
        int mid = (lt + rt) / 2;
        update(2 * x, lt, mid, i, v);
        update(2 * x + 1, mid + 1, rt, i, v);
        info[x] = min(info[2 * x], info[2 * x + 1]);
    }

    int query(int x, int lt, int rt, int l, int r) {
        if (lt > r || rt < l) return 1E9;
        if (lt >= l && rt <= r) return info[x];
        int mid = (lt + rt) / 2;
        return min(query(2 * x, lt, mid, l, r), query(2 * x + 1, mid + 1, rt, l, r));
    }

    void update(int i, int v) {
        return update(1, 1, n, i, v);
    }

    int query(int l, int r) {
        return query(1, 1, n, l, r);
    }
};

void solve() {
    int n;
    cin >> n;

    vector <int> x(n), h(n);
    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> h[i];
    }

    vector <i64> vals;
    for (int i = 0; i < n; ++i) {
        vals.push_back(x[i] + h[i]);
        vals.push_back(x[i] + h[i] + 1);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    auto get_id = [&](i64 x) -> int {
        return lower_bound(vals.begin(), vals.end(), x) - vals.begin() + 1;
    };

    int sz = siz(vals);
    SegmentTree tree(sz);
    vector <int> dp(n, 1E9);

    dp[0] = 0;
    tree.update(get_id(x[0] + h[0]), 0);
    tree.update(get_id(x[0] + h[0] + 1), 1);
    for (int i = 1; i < n; ++i) {
        i64 k = x[i] + h[i];
        dp[i] = tree.query(get_id(k), sz);
        tree.update(get_id(k), dp[i]);
        tree.update(get_id(k + 1), dp[i] + 1);
    }

    if (dp[n - 1] == 1E9) {
        cout << -1 << '\n';
        return;
    }
    debug(dp);
    cout << dp[n - 1] << '\n';
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tt = 1;
    cin >> tt;
    while (tt--) {
        solve();
    }

    return 0;
}