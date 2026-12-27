/**
 * author:      marcus06
 * created:     19-06-2026 21:45:32
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n, x;
    cin >> n >> x;
    vector <int> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];
    sort(b.begin(), b.end());

    vector <int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j) {
        return a[i] > a[j];
    });

    vector <int> ans(n);
    int j = x - 1;
    for (int i = 0; i < x; ++i) {
        ans[ord[j--]] = b[i];
    }
    j = n - 1;
    for (int i = x; i < n; ++i) ans[ord[j--]] = b[i];

    int cnt = 0;
    for (int i = 0; i < n; ++i) cnt += a[i] > ans[i];

    if (cnt != x) {
        cout << "NO" << '\n';
        return;
    }

    cout << "YES" << '\n';
    for (auto x: ans) cout << x << ' ';
    cout << '\n';
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#endif

    int tt = 1;
    cin >> tt;
    while (tt--) {
        solve();
    }

#ifdef LOCAL
    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
    std::cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n";
#endif
    return 0;
}