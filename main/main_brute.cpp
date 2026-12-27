/**
 * author:      marcus06
 * created:     30-11-2026 14:59:40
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
    int n, q;
    cin >> n >> q;

    vector <vector <int>> graph(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    vector <int> tin(n + 1), tout(n + 1);
    int timer = 0;
    auto dfs = [&](auto &&self, int u, int p) -> void {
        tin[u] = ++timer;
        for (int v: graph[u]) {
            if (v == p) continue;
            self(self, v, u);
        }  
        tout[u] = timer;
    };
    dfs(dfs, 1, 1);

    vector <set <int>> color(n + 1);
    vector <i64> sum(n + 1);
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int x, c;
            cin >> x >> c;
            for (int i = tin[x]; i <= tout[x]; ++i) {
                color[i].insert(c);
            }
        } else {
            int x;
            cin >> x;
            i64 res = 0;
            for (int i = tin[x]; i <= tout[x]; ++i) res += siz(color[i]);
            cout << res << '\n';
        }
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
#ifndef LOCAL
    freopen("snowcow.in", "r", stdin);
    freopen("snowcow.out", "w", stdout);
#endif

    int tt = 1;
    while (tt--) {
        solve();
    }

    return 0;
}