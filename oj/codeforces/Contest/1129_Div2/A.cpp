/**
 * author:      marcus06
 * created:     08-11-2026 12:50:53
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
    int n, k;
    cin >> n >> k;

    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    sort(a.begin(), a.end());

    int ans = 0;
    for (int x = 0; x <= n; ++x) {
        int sz = (x + 1) * k;
        int p = -1;
        for (int i = 0; i < n; ++i) {
            if (a[i] == x) p = i;
        }

        if (p + 1 >= sz) ans++;
        else break;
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