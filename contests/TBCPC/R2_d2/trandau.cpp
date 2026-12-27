#include <bits/stdc++.h>
using namespace std;

int n, m;
vector <pair <int, int>> cond;

namespace subtask_1 {
    bool check() {
        return (n <= 5) && (m <= 20);
    }

    int g[20];
    bool vis[20];
    void dfs(int u) {
        vis[u] = true;
        for (int v = 0; v < n; ++v) {
            if ((g[u] >> v) & 1) {
                if (vis[v] == false) dfs(v);
                g[u] |= g[v];
            }
        }
    }

    void solve() {
        int ans = m;
        for (int mask = 0; mask < (1 << m); ++mask) {
            memset(g, 0, sizeof g);
            memset(vis, 0, sizeof vis);
            for (int i = 0; i < m; ++i) {
                if ((mask >> i) & 1) {
                    auto [u, v] = cond[i];
                    g[u] |= 1 << v;
                }
            }
            for (int i = 0; i < n; ++i) dfs(i);

            bool ok = true;
            for (auto [u, v]: cond) {
                if ((g[u] >> v) & 1) continue;
                ok = false;
            }
            if (ok) ans = min(ans, __builtin_popcount(mask));
        }
        cout << ans << '\n';
    }
}; //subtask 1

void solve() {
    if (subtask_1::check()) return subtask_1::solve();
    cout << m << '\n';
}

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    freopen("trandau.inp", "r", stdin);
    freopen("trandau.out", "w", stdout);
    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        cond.emplace_back(u, v);
    }
    solve();
    return 0;
}