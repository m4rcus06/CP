/**
 * author:      marcus06
 * created:     22-12-2026 21:54:31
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
    string s;
    cin >> s;

    bool has_l = false;
    int cnt = count(s.begin(), s.end(), 'o');
    int ans = k;
    for (int i = n - 1; i >= 0; --i) {
        cnt -= s[i] == 'o';

        if (has_l && k > 0) ans = max(ans, 2 + min(i, cnt + k - 1));
        if (s[i] == 'l') has_l = true;
        if (s[i] == 'w') {
            if (has_l) ans = max(ans, 2 + min(i, cnt + k));
            if (k > 0 && i + 1 < n) ans = max(ans, 2 + min(i, cnt + k - 1));
        }
        if (k > 1 && i + 1 < n) ans = max(ans, 2 + min(i, cnt + k - 2));
    }
    if (ans < 3) ans = 0;
    ans = min(ans, n);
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