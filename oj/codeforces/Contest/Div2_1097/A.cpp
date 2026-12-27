/**
 * author:      marcus06
 * created:     06-05-2026 13:04:25
**/
#include <bits/stdc++.h>
using namespace std;
using lli = long long;

void solve() {
    int n; cin >> n;
    vector <lli> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    for (int i = n - 2; i >= 0; --i) {
        if (a[i] + a[i + 1] > a[i]) a[i] += a[i + 1];
    }
    int cnt = 0;
    for (auto x: a) cnt += (x > 0);
    cout << cnt << '\n';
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