/**
 * author:      marcus06
 * created:     07-11-2026 23:42:48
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
    int n, l;
    cin >> n >> l;

    vector <i64> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    ranges::sort(a);

    int s = sqrt(l);
    while ((s + 1) * (s + 1) < l) s++;
    while (s * s >= l) s--;

    int j = 0;
    i64 sum = accumulate(a.begin(), a.end(), 0LL) - a.back();
    i64 ans = sum;
    for (int x = 0; x <= s; ++x) {
        while (j + 1 < n && a[j] <= x) {
            sum -= a[j];
            j++;
        }

        //a.back() * x < l
        //a.back() < l / x
        int r = (x == 0 ? a.back() : (l + x - 1) / x - 1);
        //debug(x, r);
        ans = min(ans, sum - (i64) x * (n - 1 - j) + max(0LL, a.back() - r));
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