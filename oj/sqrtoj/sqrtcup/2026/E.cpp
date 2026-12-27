/**
 * author:      marcus06
 * created:     24-05-2026 13:14:56
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n, m, from, to;
    cin >> n >> m >> from >> to;
    vector <int> u(m), v(m);
    for (int i = 0; i < m; ++i) cin >> u[i] >> v[i];

    if (from < to) {
        cout << to - 1 << '\n';
    } else {
        int mxv = 0, mxu = 0;
        for (int i = 0; i < m; ++i) {
            if (u[i] < v[i]) mxv = max(mxv, v[i]);
            if (u[i] > v[i]) mxu = max(mxu, u[i]);
        }
        i64 ans = (i64) (mxv - 1) + abs(mxu - mxv) + (mxu - to);
        cout << ans << '\n';
    }
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#endif

    int tt = 1;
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