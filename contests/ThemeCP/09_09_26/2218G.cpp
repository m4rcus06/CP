/**
 * author:      marcus06
 * created:     09-09-2026 15:02:39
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

const int mod = 676767677;

void solve() {
    int n, m;
    cin >> n >> m;

    vector <int> b(n);
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
    }

    vector <vector <int>> pos(m);
    for (int i = 0; i < n; ++i) {
        pos[b[i]].push_back(i);
        if (b[i] == 0) continue;
        if (i > 0 && b[i] > b[i - 1]) continue;
        if (i + 1 < n && b[i] > b[i + 1]) continue;

        cout << 0 << '\n';
        return;
    }

    int total = siz(pos[0]);
    int ans = 1;
    for (int t = 1; t < m; ++t) {
        for (int x: pos[t]) {
            int cur = b[x];
            if (x > 0) cur = min(cur, b[x - 1]);
            if (x + 1 < n) cur = min(cur, b[x + 1]);

            if (cur == t - 1) {
                // we can freely choose 1 <= a[i] <= m since its neighbors only sit down at time t - 1
                ans = (i64) ans * total % mod;
            } else {
                //we can freely choose any integer between [total - pos[t - 1] + 1, total]
                ans = (i64) ans * siz(pos[t - 1]) % mod;
            }
        }
        total += siz(pos[t]);
    }

    cout << ans << '\n';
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