/**
 * author:      marcus06
 * created:     09-11-2026 13:52:32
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
    int k;
    cin >> k;

    vector trees(k, vector <vector <int>> ());
    vector chosen(k, vector <int> ());
    for (int i = 0; i < k; ++i) {
        int n;
        cin >> n;
        trees[i].resize(n);
        chosen[i].resize(n);

        for (int j = 0; j + 1 < n; ++j) {
            int u, v;
            cin >> u >> v;
            --u;
            --v;
            trees[i][u].push_back(v);
            trees[i][v].push_back(u);
        }
    }

    vector <pair <int, int>> un_chosen(k, {-1, -1});
    int got = -1;
    for (int i = 0; i < k; ++i) {
        auto dfs = [&](this const auto &self, int u, int p) -> void {
            bool found = false;
            for (int v: trees[i][u]) {
                if (v == p) continue;
                self(v, u);
                found = found || chosen[i][v];
            }
            if (!found) chosen[i][u] = 1;
            else un_chosen[i] = {i, u};
        };
        dfs(0, 0);
        if (un_chosen[i] == make_pair(-1, -1)) {
            un_chosen[i] = {i, 0};
        } else {
            got = i;
        }
    }

    if (got == -1) got = 0;
    for (int i = 0; i < k; ++i) {
        if (i == got) continue;
        auto [t1, v1] = un_chosen[i];
        auto [t2, v2] = un_chosen[got];
        cout << t1 + 1 << ' ' << v1 + 1 << ' ' << t2 + 1 << ' ' << v2 + 1 << '\n';
    }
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