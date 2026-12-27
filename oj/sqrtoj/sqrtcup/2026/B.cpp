/**
 * author:      marcus06
 * created:     24-05-2026 11:25:47
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

template <typename T>
bool chmax(T &a, T b) {
    if (a < b) {
        a = b;
        return true;
    }
    return false;
}

void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    vector <vector <int>> a(n, vector <int> (m));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) cin >> a[i][j];
    }

    vector <vector <int>> g(n, vector <int> (m));
    vector <vector <int>> dp(n, vector <int> (m));
    auto possible = [&](int x) -> bool {
        dp.assign(n, vector <int> (m));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) g[i][j] = (a[i][j] >= x);
        }

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (i > 0) chmax(dp[i][j], dp[i - 1][j]);
                if (j > 0) chmax(dp[i][j], dp[i][j - 1]);
                dp[i][j] += g[i][j];
            }
        }
        return (dp[n - 1][m - 1] >= k);
    };

    int l = 0, r = int(1e9) + 7;
    while (r - l > 1) {
        int mid = (l + r) >> 1;
        if (possible(mid))
            l = mid;
        else
            r = mid;
    }
    cout << l << '\n';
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