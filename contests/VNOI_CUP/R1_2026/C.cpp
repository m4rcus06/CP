/**
 * author:      marcus06
 * created:     16-05-2026 20:52:58
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;
const int inf = 1e9;

int brute(int n, int segg, int s, vector <int> a) {
    vector dp(segg + 1, vector <int> (n + 1, -inf));

    vector <i64> pre(n + 1);
    for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + a[i];

    dp[0][0] = 0;
    for (int i = 1; i <= segg; ++i) {
        for (int j = i; j <= n; ++j) {
            for (int k = i - 1; k < j; ++k) {
                i64 c = pre[j] - pre[k];
                dp[i][j] = max(dp[i][j], dp[i - 1][k] + (c <= s));
            }
        }
    }
    return dp[segg][n];
}

void solve() {
    int n, k, s;
    cin >> n >> k >> s;
    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    int cnt = 0;
    for (int i = 0; i < n; ++i) cnt += (a[i] <= s);

    if (cnt == n) {
        int ans = k - 1;
        i64 sum = 0;
        int numSegment = 1;
        for (int i = 0; i < n; ++i) {
            if (sum + a[i] <= s) {
                sum += a[i];
            } else {
                numSegment++;
                sum = a[i];
            }
        }
        if (numSegment <= k) ans = k;
        cout << ans << '\n';
    } else {
        vector <int> gaps;
        int lst = -1;
        for (int i = 0; i < n; ++i) {
            if (a[i] > s) {
                if (lst != -1) gaps.push_back(i - lst - 1);
                lst = i;
            }
        }
        sort(gaps.begin(), gaps.end());

        int ans = cnt;
        for (auto d: gaps) {
            if (n - d - 1 <= k) {
                ans -= min(d, n - k);
                n = k;
                break;
            }
            ans -= d;
            n -= d + 1;
        }
        cout << max(0, ans - (n - k)) << '\n';
    }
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