/**
 * author:      marcus06
 * created:     02-09-2026 16:01:27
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

    vector <int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector <i64> suffix_sum(n);
    for (int i = n - 1; i >= 0; --i) {
        suffix_sum[i] = a[i];
        if (i + 1 < n) suffix_sum[i] += suffix_sum[i + 1];
    }

    vector <int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j) {
        return suffix_sum[i] < suffix_sum[j];
    });

    vector <int> ans(n);
    for (int i = 0; i < n; ++i) {
        ans[ord[i]] = i;
    }

    debug(suffix_sum);
    for (int i = 0; i < n; ++i) {
        cout << ans[i] + 1 << ' ';
    }
    cout << '\n';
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