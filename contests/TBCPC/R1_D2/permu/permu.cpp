/**
 * author:      marcus06
 * created:     15-05-2026 21:24:51
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;
const int mod = int(1e9) + 7;

void solve() {
    int n; cin >> n;
    vector <int> q(n);
    for (int i = 0; i < n; ++i) {
        cin >> q[i];
        --q[i];
    }

    vector <int> p_odd, p_even;
    vector <int> q_odd, q_even;
    for (int i = 0; i < n; ++i) {
        if (i & 1) {
            p_odd.push_back(i);
            q_odd.push_back(i);
        } else {
            p_even.push_back(i);
            q_even.push_back(i);
        }
    }

    vector <int> vis(n);
    auto calc = [&](vector <int>& idxP, vector <int>& idxQ) -> int {
        for (auto x: idxQ) {
            if (vis[q[x]]) return 0;
        }
        for (auto x: idxQ) vis[q[x]] = 1;

        vector <int> pos(n, -1);
        for (int i = 0; i < siz(idxP); ++i) pos[idxP[i]] = i;

        vector <pair <int, int>> range(n, {-1, -1});
        for (auto i: idxQ) {
            int v = q[i];

            vector <int> cand;
            if (i > 0 && pos[i - 1] != -1) cand.push_back(pos[i - 1]);
            if (i + 1 < n && pos[i + 1] != -1) cand.push_back(pos[i + 1]);

            if (range[v].first == -1) {
                range[v] = {cand.front(), cand.back()};
            } else {
                range[v].first = max(range[v].first, cand.front());
                range[v].second = min(range[v].second, cand.back());
            }
            if (range[v].first > range[v].second) return 0;
        }

        vector <int> fixed(siz(idxP), -1), free(siz(idxP), -1);
        for (int i = 0; i < n; ++i) {
            auto r = range[i];
            if (r.first == -1) continue;
            if (r.first == r.second) {
                if (fixed[r.first] != -1) return 0;
                fixed[r.first] = 1;
            } else {
                free[r.first] = 1;
            }
        }

        vector <vector <int>> dp(siz(idxP) + 1, vector <int> (2));
        dp[0][0] = 1;
        for (int i = 0; i < siz(idxP); ++i) {
            for (int j = 0; j < 2; ++j) {
                if (fixed[i] != -1) {
                    if (j == 1) continue;
                    if (free[i] != -1) {
                        (dp[i + 1][1] += dp[i][j]) %= mod;
                    } else {
                        (dp[i + 1][0] += dp[i][j]) %= mod;
                    }
                } else {
                    if (free[i] != -1) {
                        if (j == 0) (dp[i + 1][0] += dp[i][j]) %= mod;
                        (dp[i + 1][1] += dp[i][j]) %= mod;
                    } else {
                        (dp[i + 1][0] += dp[i][j]) %= mod;
                    }
                }
            }
        }
        return dp[siz(idxP)][0];
    };
    
    int ans = (i64) calc(p_odd, q_even) * calc(p_even, q_odd) % mod;
    int k = n - accumulate(vis.begin(), vis.end(), 0);
    for (int i = 1; i <= k; ++i) ans = (i64) ans * i % mod;
    cout << ans << '\n';
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#else
    freopen("permu.inp", "r", stdin);
    freopen("permu.out", "w", stdout);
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