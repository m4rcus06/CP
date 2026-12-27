/**
 * author:      marcus06
 * created:     26-12-2026 21:49:14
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
    i64 n, m, l1, r1, l2, r2;
    cin >> n >> m >> l1 >> r1 >> l2 >> r2;

    i64 dx = l2 - l1 - 1;
    i64 dy = l1 - l2 - 1;

    if (dx >= 0) {
        cout << (n > l1 ? "Fish" : "Cat") << '\n';
        return;
    }
    if (dy >= 0) {
        cout << (m + l1 > l2 ? "Cat" : "Fish") << '\n';
        return;
    }

    i64 t = min(n / abs(dx), m / abs(dy));
    n += t * dx;
    m += t * dy;
    while (true) {
        if (n > l1) {
            n -= l1 + 1;
            m += l1;
        } else {
            cout << "Cat" << '\n';
            return;
        }
        if (m > l2) {
            m -= l2 + 1;
            n += l2;
        } else {
            cout << "Fish" << '\n';
            return;
        }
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