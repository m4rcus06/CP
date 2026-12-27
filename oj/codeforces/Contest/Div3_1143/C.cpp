/**
 * author:      marcus06
 * created:     25-12-2026 13:18:38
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

    vector <int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector <int> l(n), r(n);
    l[0] = a[0];
    for (int i = 1; i < n; ++i) {
        l[i] = min(a[i], l[i - 1] + 1);
    }

    r[n - 1] = a[n - 1];
    for (int i = n - 2; i >= 0; --i) {
        r[i] = min(a[i], r[i + 1] + 1);
    }

    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (i > 0 && a[i] > l[i - 1] + 1) {
            cout << -1 << '\n';
            return;
        }
        if (i + 1 < n && a[i] > r[i + 1] + 1) {
            cout << -1 << '\n';
            return;
        }
        
        if (i > 0 && a[i] == l[i - 1] + 1) continue;
        if (i + 1 < n && a[i] == r[i + 1] + 1) continue;
        ans++;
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