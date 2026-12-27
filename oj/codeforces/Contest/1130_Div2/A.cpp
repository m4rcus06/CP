/**
 * author:      marcus06
 * created:     09-11-2026 12:35:47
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


    vector <int> b(a.begin(), a.begin() + n - k + 1);
    sort(b.begin(), b.end());

    int mex = 0;
    for (auto v: b) mex += (mex == v);

    if (mex == n - k + 1) {
        cout << -1 << '\n';
        return;
    }

    int p = find(a.begin(), a.end(), mex) - a.begin();
    int q = max_element(a.begin(), a.begin() + n - k + 1) - a.begin();
    cout << p + 1 << ' ' << q + 1 << '\n';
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