/**
 * author:      marcus06
 * created:     24-05-2026 20:49:31
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

struct DSU {
    int n;
    vector <int> p, siz;
    DSU(int _n): n(_n) {
        p.resize(n);
        siz.resize(n, 1);
        iota(p.begin(), p.end(), 0);
    }

    int find(int u) {
        return (u == p[u] ? u : p[u] = find(p[u]));
    }
    int size(int u) {
        return siz[find(u)];
    }
    bool unite(int u, int v) {
        u = find(u), v = find(v);
        if (u == v) return false;
        if (siz[u] < siz[v]) swap(u, v);
        siz[u] += siz[v];
        p[v] = u;
        return true;
    }
};

void solve() {
    int n;
    cin >> n;
    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector <array <int, 3>> edges;
    for (int i = 0; i < n; ++i) {
        if (i > 0) edges.push_back({abs(a[i] - a[i - 1]), i, i - 1});
        if (i + 1 < n) edges.push_back({abs(a[i] - a[i + 1]), i, i + 1});
    }
    sort(edges.begin(), edges.end());

    DSU dsu(n);
    vector <i64> ans(n);
    for (int k = n - 1; k >= 1; --k) {
        while (!edges.empty() && edges.back()[0] >= k) {
            auto [w, u, v] = edges.back(); edges.pop_back();
            int x = dsu.size(u), y = dsu.size(v);
            if (dsu.unite(u, v)) ans[k] += (i64) x * y;
        }
    }
    for (int i = n - 2; i >= 1; --i) ans[i] += ans[i + 1];

    for (int i = 1; i < n; ++i) cout << ans[i] << ' ';
    cout << '\n';
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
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