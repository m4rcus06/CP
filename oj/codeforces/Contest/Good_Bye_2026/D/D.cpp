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
    int n, m;
    cin >> n >> m;

    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector <int> b(m);
    for (int i = 0; i < m; ++i) cin >> b[i];

    i64 ans = -1E18;
    auto work = [&](auto x, auto y) -> void {
        sort(x.begin(), x.end(), greater <int> ());
        sort(y.begin(), y.end(), greater <int> ());

        i64 s = 0;
        int sz = min(siz(x), siz(y));
        for (int i = 0; i < sz; ++i) {
            s += x[i] + y[i];
            if (i + 1 < sz) ans = max(ans, s * 2 + max(x[i + 1], y[i + 1]));
            ans = max(ans, s * 2 - min(x[i], y[i]));
        }
        ans = max(ans, s * 2 - min(x[sz - 1], y[sz - 1]));
        if (sz < siz(x)) ans = max(ans, s * 2 + x[sz]);
        if (sz < siz(y)) ans = max(ans, s * 2 + y[sz]);
    };
    work(a, b);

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
