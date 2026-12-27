/**
 * author:      marcus06
 * created:     24-05-2026 12:56:02
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    vector <int> a(k);
    for (int i = 0; i < k; ++i) cin >> a[i];

    int x = 0, y = 0;
    int dir = 1;
    vector <vector <int>> ans(n, vector <int> (m));
    for (int i = 0; i < k; ++i) {
        while (a[i]--) {
            ans[x][y] = i;
            y += dir;
            if (y >= m) {
                y = m - 1;
                dir *= -1;
                x++;
            }
            if (y < 0) {
                y = 0;
                dir *= -1;
                x++;
            }
        }
    }

    cout << "YES\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cout << ans[i][j];
        }
        cout << '\n';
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