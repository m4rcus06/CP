/**
 * author:      marcus06
 * created:     22-12-2026 21:39:06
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
    string s;
    cin >> s;

    if (s.back() == 'L') {
        cout << -1 << '\n';
        return;
    }

    i64 ans = 1;
    for (int i = siz(s) - 1; i >= 0; --i) {
        if (s[i] == 'L') {
            ans += 1;
        } else {
            ans += ans + 1;
        }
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