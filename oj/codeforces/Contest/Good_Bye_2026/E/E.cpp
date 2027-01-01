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

    vector <int> mookes(n + 1);
    for (int i = 0; i < n; ++i) cin >> mookes[i];

    vector <vector <int>> graph(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    int mx_mookes = *max_element(mookes.begin(), mookes.end());
    priority_queue <pair <int, int>> pq;
    vector <int> dist(n, -1);
    for (int i = 0; i < n; ++i) {
        if (mookes[i] == mx_mookes) {
            pq.push({0, i});
            dist[i] = 0;
        }
    }

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        d = -d;
        if (d > dist[u]) continue;

        for (int v: graph[u]) {
            int nxt = max(dist[u] + 1, mx_mookes - mookes[v]);
            if (dist[v] == -1 || dist[v] > nxt) {
                dist[v] = nxt;
                pq.push({-dist[v], v});
            }
        }
    }

    cout << *max_element(dist.begin(), dist.end()) << '\n';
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
