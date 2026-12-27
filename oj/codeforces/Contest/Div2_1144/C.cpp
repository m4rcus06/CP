/**
 * author:      marcus06
 * created:     27-12-2026 00:06:52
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
    vector <int> mn, mx;

    SegmentTree(int _n): n(_n) {
        mn.resize(n << 2);
        mx.resize(n << 2);
    }

    void update(int x, int lt, int rt, int i, int v) {
        if (lt == rt) {
            mn[x] = mx[x] = v;
            return;
        }
        int mid = (lt + rt) >> 1;
        if (i <= mid) update(2 * x, lt, mid, i, v);
        else update(2 * x + 1, mid + 1, rt, i, v);
        mn[x] = min(mn[2 * x], mn[2 * x + 1]);
        mx[x] = max(mx[2 * x], mx[2 * x + 1]);
    }

    int walk(int x, int lt, int rt, int v) {
        if (v > mx[x] || v < mn[x]) return -1;
        if (rt - lt <= 1) return lt;
        int mid = (lt + rt) >> 1;
        int pos = walk(2 * x, lt, mid, v);
        if (pos == -1) pos = walk(2 * x + 1, mid + 1, rt, v);
        if (pos == -1) pos = mid;
        return pos;
    }
};

void solve() {
    int n, q;
    cin >> n >> q;

    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    SegmentTree st(n);
    for (int i = 0; i < n; ++i) st.update(1, 0, n - 1, i, a[i]);

    while (q--) {
        int t;
        cin >> t;

        if (t == 1) {
            int p, v;
            cin >> p >> v;
            --p;
            st.update(1, 0, n - 1, p, v);
        } else {
            int x;
            cin >> x;
            int ans = st.walk(1, 0, n - 1, x);
            if (ans != -1) ans += 1;
            if (ans == n) ans--;
            cout << ans << '\n';
        }
    }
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