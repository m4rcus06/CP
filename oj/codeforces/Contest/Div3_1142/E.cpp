/**
 * author:      marcus06
 * created:     22-12-2026 22:34:22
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
    int n;
    cin >> n;

    vector <int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    //0 swapped, 1 stand still
    vector <vector <i64>> dp(n + 1, vector <i64> (2, 1E18));
    dp[2][0] = dp[2][1] = abs(a[1] - a[2]);
    dp[1][0] = 0;
    for (int i = 3; i <= n; ++i) {
        dp[i][0] = min(dp[i][0], dp[i - 1][1] + abs(a[i] - a[i - 2]));
        dp[i][0] = min(dp[i][0], dp[i - 1][0] + abs(a[i] - a[i - 1]));
        dp[i][1] = min(dp[i][1], dp[i - 2][0] + abs(a[i] - a[i - 2]) + abs(a[i] - a[i - 1]));
        if (i > 3) dp[i][1] = min(dp[i][1], dp[i - 2][1] + abs(a[i] - a[i - 3]) + abs(a[i] - a[i - 1]));
    }

    cout << min(dp[n][0], dp[n][1]) << '\n';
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