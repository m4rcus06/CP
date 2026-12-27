/**
 * author:      marcus06
 * created:     07-11-2026 21:35:37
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

    vector <int> b(n);
    for (int i = 0; i < n; ++i) cin >> b[i];

    int x = 0, y = 0;
    for (auto v: a) x += (v % 2);
    for (auto v: b) y += (v % 2);
    
    if (x <= y) {
        if (k % 2 == 1 || x == y) {
            cout << "YES" << '\n';
        } else {
            cout << "NO" << '\n';
        }
    } else {
        if (k % 2 == 0) {
            cout << "YES" << '\n';
        } else {
            cout << "NO" << '\n';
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