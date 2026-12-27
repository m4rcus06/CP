/**
 * author:      marcus06
 * created:     28-05-2026 15:45:38
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

class DSU {
    vector <int> p, sz;
    vector <pair <int&, int>> history;
public:
    DSU(int n) : p(n), sz(n, 1) {
        iota(p.begin(), p.end(), 0);
    }

    int root(int x) {
        return (x == p[x] ? x : root(p[x]));
    }

    bool unite(int u, int v) {
        u = root(u), v = root(v);
        if (u == v) return false;
        if (sz[u] < sz[v]) swap(u, v);

        history.push_back({sz[u], sz[u]});
        history.push_back({p[v], v});

        sz[u] += sz[v];
        p[v] = u;
        return true;
    }

    int snapshot() {
        return siz(history);
    }

    void rollback(int T) {
        while (snapshot() > T) {
            history.back().first = history.back().second;
            history.pop_back();
        }
    }
};



void solve() {
    int n, m;
    cin >> n >> m;
    vector <int> c(n), d(n);
    for (int i = 0; i < n; ++i) {
        cin >> c[i];
        --c[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> d[i];
        --d[i];
    }

    vector <vector <int>> pos_c(n), pos_d(n);
    for (int i = 0; i < n; ++i) {
        pos_c[c[i]].push_back(i);
        pos_d[d[i]].push_back(i);
    }

    vector <vector <int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u, --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    for (int i = 0; i < n; ++i) {
        if (d[i] > c[i]) {
            cout << 0 << '\n';
            return;
        }
    }

    DSU dsu(n);
    vector <bool> active(n);
    vector <vector <int>> t(n << 2);
    function <void(int, int, int, int, int, int)> add = [&](int x, int l, int r, int u, int v, int i) {
        if (l > v || r < u) return;
        if (l >= u && r <= v) {
            t[x].push_back(i);
            return;
        }
        int mid = (l + r) >> 1;
        add(2 * x, l, mid, u, v, i);
        add(2 * x + 1, mid + 1, r, u, v, i);
    };
    for (int i = 0; i < n; ++i) {
        add(1, 0, n - 1, d[i], c[i], i);
    }

    vector <bool> good(n);
    vector <bool> hasSrc(n);
    function <void(int, int, int)> compute = [&](int x, int l, int r) {
        int curTime = dsu.snapshot();
        for (auto u: t[x]) {
            active[u] = true;
            for (auto v: g[u]) {
                if (active[v]) dsu.unite(u, v);
            }
        }

        if (l == r) {
            for (auto x: pos_c[l]) hasSrc[dsu.root(x)] = 1;
            for (auto x: pos_d[l]) {
                if (hasSrc[dsu.root(x)]) good[x] = 1;
            }
            for (auto x: pos_c[l]) hasSrc[dsu.root(x)] = 0;
        } else {
            int mid = (l + r) >> 1;
            compute(2 * x, l, mid);
            compute(2 * x + 1, mid + 1, r);
        }

        dsu.rollback(curTime);
        for (auto u: t[x]) active[u] = false;
    };
    compute(1, 0, n - 1);

    int sum = accumulate(good.begin(), good.end(), 0);
    cout << (sum == n) << '\n';
}       

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#else
    freopen("park.inp", "r", stdin);
    freopen("park.out", "w", stdout);
#endif

    int tt = 1;
    cin >> tt;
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