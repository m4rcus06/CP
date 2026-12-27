/**
 * author:      marcus06
 * created:     19-06-2026 23:55:15
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;

    if (m == 0) {
        cout << "inf" << '\n';
        return;
    }

    vector g(n, vector <array <int, 3>> ());
    vector <array <int, 3>> edges;
    vector <int> deg(n);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        --u, --v;
        deg[u]++, deg[v]++;
        edges.push_back({u, v, w});
        g[u].push_back({v, w, i});
        g[v].push_back({u, w, i});
    }

    if (deg[n - 1] == 0) {
        cout << "inf" << '\n';
        return;
    }

    queue <int> q;
    q.push(0);
    vector <bool> vis(n);
    vis[0] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto [v, w, id]: g[u]) {
            if (vis[v] == false) {
                vis[v] = true;
                q.push(v);
            }
        }
    }
    if (vis[n - 1] == false) {
        cout << "inf" << '\n';
        return;
    }

    vector <array <int, 3>> cur;
    vector <bool> inList(m);
    for (auto [v, w, id]: g[0]) {
        cur.push_back({w, v, id});
        inList[id] = true;
    }
    sort(cur.begin(), cur.end());

    i64 ans = 0;
    vector <pair <string, int>> rounds;
    vector <bool> active(n);
    active[0] = true;
    while (!cur.empty()) {
        vector <array <int, 3>> new_cur;
        for (auto [w, u, id]: cur) {
            if (active[edges[id][0]] && active[edges[id][1]]) continue;
            new_cur.push_back({w, u, id});
        }
        cur = move(new_cur);
        sort(cur.begin(), cur.end(), greater <array <int, 3>> ());
        
        auto [min_w, u, id] = cur.back();
        vector <int> cand;
        while (!cur.empty() && cur.back()[0] == min_w) {
            cand.push_back(cur.back()[1]);
            cur.pop_back();
        }

        for (auto &[x, y, id]: cur) x -= min_w;
        ans += min_w;
        // if (min_w > 0) {
        //     cout << "EDGE: " << u << ' ' << min_w << ' ' << id << endl;
        // }
        string s;
        for (int i = 0; i < n; ++i) {
            if (active[i]) s += '1';
            else s += '0';
        }
        rounds.push_back({s, min_w});
        
        bool stop = false;
        for (auto u: cand) {
            if (u == n - 1) {
                stop = true;
            }
            active[u] = true;
            for (auto [v, w, id]: g[u]) {
                if (inList[id]) continue;
                if (active[v] == false) {
                    inList[id] = true;
                    cur.push_back({w, v, id});
                }
            }
        }
        if (stop) break;
    }

    cout << ans << ' ' << siz(rounds) << '\n';
    for (auto [s, w]: rounds) cout << s << ' ' << w << '\n';
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#endif

    int tt = 1;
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