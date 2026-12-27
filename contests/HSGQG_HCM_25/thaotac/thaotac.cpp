/**
 * author:      marcus06
 * created:     09-05-2026 21:52:07
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using lli = long long;
const int N = int(1e5) + 5;

int n, q, a[N], l[N], r[N];
namespace subtask_1 {
    bool check() {
        return (n <= 100 && q <= 100);
    }
    void solve() {
        for (int i = 1; i <= q; ++i) {
            lli ans = 0;
            for (int x = l[i]; x <= r[i]; ++x) {
                for (int y = l[i]; y <= r[i]; ++y) {
                    ans += a[x] % a[y];
                }
            }
            cout << ans << '\n';
        }
    }
} //subtask 1

namespace subtask_2 {
    bool check() {
        int mx = *max_element(a + 1, a + n + 1);
        return (n <= 5e4 && q <= 1e5 && mx <= 10);
    }

    int cnt[N][11];
    int cur[11];
    void solve() {
        for (int i = 1; i <= n; ++i) {
            for (int x = 1; x <= 10; ++x) cnt[i][x] = cnt[i - 1][x];
            cnt[i][a[i]]++;
        }
        for (int i = 1; i <= q; ++i) {
            for (int x = 1; x <= 10; ++x) {
                cur[x] = cnt[r[i]][x] - cnt[l[i] - 1][x];
            }
            
            lli ans = 0;
            for (int x = 1; x <= 10; ++x) {
                for (int y = 1; y <= 10; ++y) {
                    int v = x % y;
                    ans += v * cur[x] * cur[y];
                }
            }
            cout << ans << '\n';
        }
    }
} //subtask 2

namespace subtask_3 {
    bool check() {
        return (n <= 1e3 && q <= 1e5);
    }

    const int MAX = 1e3 + 5;
    lli dp[MAX][MAX];
    void solve() {
        for (int i = 1; i <= n; ++i) {
            for (int j = i; j <= n; ++j) {
                dp[i][j] += a[i] % a[j];
                dp[i][j] += a[j] % a[i];
            }
        }
        for (int len = 2; len <= n; ++len) {
            for (int i = 1; i + len - 1 <= n; ++i) {
                int j = i + len - 1;
                dp[i][j] += dp[i + 1][j];
                dp[i][j] += dp[i][j - 1];
                dp[i][j] -= dp[i + 1][j - 1];
            }
        }
        for (int i = 1; i <= q; ++i) {
            cout << dp[l[i]][r[i]] << '\n';
        }
    }
} //subtask 3

namespace subtask_4 {
    const int MAX_VAL = int(1e3) + 5;
    const int MAX_N = int(1e4) + 5;

    int cnt[MAX_VAL][MAX_N], cur_freq[MAX_VAL];
    lli take_away[MAX_VAL];
    void solve() {
        int mx = *max_element(a + 1, a + n + 1);
        //cout << "Halo" << endl;
        for (int x = 1; x <= mx; ++x) {
            for (int i = 1; i <= n; ++i) cnt[x][i] = cnt[x][i - 1] + (a[i] == x);
        }

        for (int i = 1; i <= q; ++i) {
            //cout << "HI" << endl;
            //reset
            int len = r[i] - l[i] + 1;
            for (int x = 1; x <= mx; ++x) take_away[x] = cur_freq[x] = 0;
            //offline update
            for (int x = 1; x <= mx; ++x) {
                int freq = cnt[x][r[i]] - cnt[x][l[i] - 1];
                cur_freq[x] = freq;
                if (freq == 0) continue;
                for (int k = 1; x * k <= mx; ++k) {
                    take_away[k * x] += k * x * freq;
                    if ((k + 1) * x <= mx) take_away[(k + 1) * x] -= k * x * freq;
                }
            }
            //cout << "How did we get here" << endl;
            lli ans = 0;
            for (int x = 1; x <= mx; ++x) {
                take_away[x] += take_away[x - 1];
                int freq = cur_freq[x];
                if (freq == 0) continue;
                lli add = (lli) freq * x * len - take_away[x] * freq;
                ans += add;
            }
            //cout << "i made it here" << endl;
            cout << ans << '\n';
        }
    }
};

void solve() {
    cin >> n >> q;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= q; ++i) cin >> l[i] >> r[i];

    if (subtask_1::check()) return subtask_1::solve();
    if (subtask_2::check()) return subtask_2::solve();
    if (subtask_3::check()) return subtask_3::solve();
    return subtask_4::solve();
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#else
    freopen("thaotac.inp", "r", stdin);
    freopen("thaotac.out", "w", stdout);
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