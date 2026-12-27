/**
 * author:      marcus06
 * created:     26-12-2026 21:44:09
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

    string s;
    cin >> s;

    int l = 0;
    int ans = 0;
    while (l < n) {
        int r = l;
        while (r + 1 < n && s[r + 1] == s[l]) r++;
        if (s[l] == 'R') {
            ans += (r - l + 1) / 2;
        } else {
            ans += r - l + 1;
        }
        l = r + 1;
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