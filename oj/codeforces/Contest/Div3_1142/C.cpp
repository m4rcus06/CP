/**
 * author:      marcus06
 * created:     22-12-2026 21:46:37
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

i64 sum(i64 l, int x) {
    i64 r = l + x - 1;
    return (l + r) * (r - l + 1) / 2;
}

void solve() {
    int n, s;
    cin >> n >> s;

    i64 l = 0, r = s;
    while (r - l > 1) {
        i64 mid = (l + r) / 2;

        if (sum(mid, n) >= s) {
            r = mid;
        } else {
            l = mid;
        }
    }

    vector <int> ans;
    for (int i = 0; i < n; ++i) ans.push_back(r + i);

    i64 cur = sum(r, n);
    for (int k = n; k >= 1; --k) {
        if (cur - k >= s) {
            for (int j = k - 1; j >= 0; --j) ans[j]--;
            cur -= k;
        }
    }

    if (cur == s && ans[0] > 0) {
        for (int x: ans) cout << x << ' ';
        cout << '\n';
    } else {
        cout << -1 << '\n';
    }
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