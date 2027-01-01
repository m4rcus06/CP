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

    function <int(vector <int>, int)> f = [&](const vector <int> &value, int b) {
        if (b < 0 || siz(value) <= 1) return 0;

        vector <int> on, off;
        for (int x: value) {
            if (x >> b & 1) on.push_back(x);
            else off.push_back(x);
        }

        int res = 1 << 20;
        if (siz(on) >= k) res = min(res, f(on, b - 1));
        if (siz(off) >= k) res = min(res, f(off, b - 1));
        if (siz(on) < k && siz(off) < k) {
            res = min(res, f(value, b - 1) + (1 << b));
        }
        return res;
    };
    cout << f(a, 20) << '\n';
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
