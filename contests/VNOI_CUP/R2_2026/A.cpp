/**
 * author:      marcus06
 * created:     30-05-2026 20:31:27
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n; cin >> n;
    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    if (n < 3) {
        cout << 0 << '\n';
        return;
    }

    vector <i64> pre(n + 1);
    for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + a[i];

    i64 ans = 0;
    if (n % 3 == 0) {
        ans = pre[n];
    } else if (n % 3 == 1) {
        for (int i = 1; i <= n; ++i) {
            if ((i - 1) % 3 == 0 && (n - i) % 3 == 0) {
                ans = max(ans, pre[i - 1] + pre[n] - pre[i]);
            }
        }
    } else {
        for (int i = 1; i <= n; ++i) {
            for (int j = i + 1; j <= n; ++j) {
                if ((i - 1) % 3 == 0 && (j - i - 1) % 3 == 0 && (n - j) % 3 == 0) {
                    ans = max(ans, pre[i - 1] + pre[j - 1] - pre[i] + pre[n] - pre[j]);
                }
            }
        }
    }
    cout << ans << '\n';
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