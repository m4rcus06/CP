/**
 * author:      marcus06
 * created:     06-05-2026 15:12:23
**/
#include <bits/stdc++.h>
using namespace std;
using lli = long long;

void solve() {
    int n, q; cin >> n >> q;
    vector <int> fat(n);
    for (int i = 1; i < n; ++i) {
        cin >> fat[i];
        --fat[i];
    }

    vector <int> l(n);
    for (int i = 1; i < n; ++i) cin >> l[i];

    vector <int> childs_cnt(n);
    vector <vector <int>> childs(n);
    for (int i = 1; i < n; ++i) {
        int u = fat[i];
        childs[u].push_back(i);
        childs_cnt[u]++;
    }

    vector <map <int, int>> next(n);
    function <void(int)> dfs = [&](int u) -> void {
        for (int v : childs[u]) dfs(v);

        int sz = childs_cnt[u];
        for (int i = 0; i < sz; ++i) {
            int v = childs[u][i];
            int sz_v = childs_cnt[v];
            if (sz_v == 0) {
                next[u][i] = v;
            } else {
                int ii = (i + l[v]) % sz_v;
                next[u][i] = next[v][ii];
            }
            // if (u == 0 && i == 0) {
            //     cout << v << ' ' << next[u][i] << endl;
            // }
        }
    };
    dfs(0);


    int skibidi = childs_cnt[0];
    while (q--) {
        lli m; cin >> m;
        if (n == 1) {
            cout << 1 << ' ';
            continue;
        }
        m %= skibidi;
        cout << next[0][m] + 1 << ' ';
    }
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