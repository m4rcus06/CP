/**
 * author:      marcus06
 * created:     31-05-2026 16:03:13
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n, q;
    cin >> n >> q;
    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector <int> nxt(n);
    for (int i = 0; i < n; ++i) nxt[i] = i + 1;
    for (int i = n - 1; i >= 0; --i) {
        while (nxt[i] < n && a[i] >= a[nxt[i]]) nxt[i] = nxt[nxt[i]];
    }

    int LG = 31 - __builtin_clz(n);
    vector f(LG + 1, vector <int> (n));
    f[0] = nxt;
    for (int i = 1; i <= LG; ++i) {
        for (int j = 0; j < n; ++j) {
            int lst = f[i - 1][j];
            f[i][j] = (lst == n ? n : f[i - 1][lst]);
        }
    }

    while (q--) {
        int l, r;
        cin >> l >> r;
        l--, r--;

        int ans = 1, pos = l;
        for (int k = LG; k >= 0; --k) {
            if (f[k][pos] <= r) {
                ans += 1 << k;
                pos = f[k][pos];
            }
        }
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