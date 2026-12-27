/**
 * author:      marcus06
 * created:     31-05-2026 15:11:45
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
    int n, m;
    cin >> n >> m;
    vector <int> a(n), b(m);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < m; ++i) cin >> b[i];

    vector dp(n + 1, vector <int> (m + 1));
    vector trace(n + 1, vector <pair <int, int>> (m + 1));
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= m; ++j) {
            if (i < n) {
                if (chmax(dp[i + 1][j], dp[i][j])) {
                    trace[i + 1][j] = {i, j};
                }
            }
            if (j < m) {
                if (chmax(dp[i][j + 1], dp[i][j])) {
                    trace[i][j + 1] = {i, j};
                }
            }
            if (i < n && j < m) {
                if (a[i] == b[j]) {
                    if (chmax(dp[i + 1][j + 1], dp[i][j] + 1)) {
                        trace[i + 1][j + 1] = {i, j};
                    }
                }
            }
        }
    }

    cout << dp[n][m] << '\n';
    vector <int> seq;
    int x = n, y = m;
    while (true) {
        if (x == 0 && y == 0) break;
        if (a[x - 1] == b[y - 1]) {
            seq.push_back(a[x - 1]);
        }
        tie(x, y) = trace[x][y];
    }
    reverse(seq.begin(), seq.end());

    for (auto x: seq) cout << x << ' ';
    cout << '\n';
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