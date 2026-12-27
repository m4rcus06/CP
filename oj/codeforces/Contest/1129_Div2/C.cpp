/**
 * author:      marcus06
 * created:     08-11-2026 13:14:23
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

void solve() {
    int n, m;
    cin >> n >> m;

    vector <vector <int>> graph(n);
    for (int i = 0; i + 1 < n; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    vector <int> v(m);
    for (int i = 0; i < m; ++i) {
        cin >> v[i];
        --v[i];
    }

    vector <int> label(n);
    int cnt = 0;
    auto dfs = [&](this const auto &self, int u, int p) -> void {
        label[u] = cnt;
        for (int v: graph[u]) {
            if (v == p) continue;
            if (u == 0) cnt++;
            self(v, u);
        }
    };
    dfs(0, 0);

    vector <int> dist_to_n(n);
    auto dfs2 = [&](this const auto &self, int u, int p) -> void {
        for (int v: graph[u]) {
            if (v == p) continue;
            dist_to_n[v] = dist_to_n[u] + 1;
            self(v, u);
        }
    };
    dfs2(n - 1, n - 1);

    int ans = dist_to_n[0];
    for (int i = 0; i < m; ++i) {
        if (label[v[i]] == label[n - 1]) {
            ans = max(ans, 1 + dist_to_n[v[i]]);
        }
    }
    cout << ans << '\n';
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