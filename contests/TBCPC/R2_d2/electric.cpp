#include <bits/stdc++.h>
using i64 = long long;
using namespace std;

class DSU {
    int n;
    vector <int> p, sz;
public:
    DSU(int _n): n(_n), p(n), sz(n, 1) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int u) {
        return (u == p[u] ? u : p[u] = find(p[u]));
    }
    bool unite(int u, int v) {
        u = find(u); v = find(v);
        if (u == v) return false;
        if (sz[u] < sz[v]) swap(u, v);
        sz[u] += sz[v];
        p[v] = u;
        return true;
    }
};

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    freopen("electric.inp", "r", stdin);
    freopen("electric.out", "w", stdout);

    int n, m;
    cin >> n >> m;
    vector <array <int, 3>> edges;
    for (int i = 1; i <= n; ++i) {
        int x; cin >> x;
        edges.push_back({x, 0, i});
    }
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        edges.push_back({w, u, v});
    }
    sort(edges.begin(), edges.end());

    DSU dsu(n + 1);
    i64 ans = 0;
    for (auto [w, u, v]: edges) {
        if (dsu.unite(u, v)) ans += w;
    }

    cout << ans << '\n';
    return 0;
}