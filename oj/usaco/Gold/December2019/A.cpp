#include <bits/stdc++.h>
using namespace std;
using lli = long long;

const int MAX = 305;

int dp[MAX][MAX], mx[MAX][MAX][MAX];
int values[MAX][MAX];

void solve() {
    int N, M; cin >> N >> M;
    for (int i = 0; i < M; ++i) {
        int w, l, r;
        cin >> w >> l >> r;
        values[l][r] = w;
    }

    for (int i = 1; i <= N; ++i) {
        for (int len = 1; len <= N; ++len) {
            for (int l = 1; l + len - 1 <= N; ++l) {
                int r = l + len - 1;
                if (i < l || i > r) continue;
                int c = max({values[l][r], mx[i][l + 1][r], mx[i][l][r - 1]});
                mx[i][l][r] = max(mx[i][l][r], c);
            }
        }
    }

    for (int len = 1; len <= N; ++len) {
        for (int l = 1; l + len - 1 <= N; ++l) {
            int r = l + len - 1;
            for (int k = l; k < r; ++k) {
                dp[l][r] = max(dp[l][r], dp[l][k] + dp[k + 1][r]);
            }
            for (int k = l; k <= r; ++k) {
                dp[l][r] = max(dp[l][r], dp[l][k - 1] + dp[k + 1][r] + mx[k][l][r]);
            }
        }
    }
    cout << dp[1][N] << '\n';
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