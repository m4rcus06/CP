/**
 * author:      marcus06
 * created:     09-09-2026 13:53:27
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
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    vector <int> color(n, -1);
    int ans = 0;
    auto work = [&](int src) -> void {
        bool bipartite = true;
        queue <int> q;
        color[src] = 0;
        q.push(src);

        array <int, 2> cnt{};
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cnt[color[u]]++;

            for (int v: graph[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    q.push(v);
                }
                else if (color[u] == color[v]) {
                    bipartite = false;
                }
            }
        }

        if (bipartite) {
            ans += max(cnt[0], cnt[1]);
        }
    };

    for (int i = 0; i < n; ++i) {
        if (color[i] == -1) {
            work(i);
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