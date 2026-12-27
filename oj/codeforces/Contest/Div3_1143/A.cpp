/**
 * author:      marcus06
 * created:     24-12-2026 21:44:58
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
    int a, d, l, r, k;
    cin >> a >> d >> l >> r >> k;
    if (l <= a && a <= r) a = r + 1;

    for (int i = 1; i < k; ++i) {
        a += d;
        if (l <= a && a <= r) a = r + 1;
    }
    cout << a << '\n';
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