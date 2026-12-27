/**
 * author:      marcus06
 * created:     19-06-2026 22:13:24
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

const int mod = 998244353;

int Pow(int a, int n, int p = mod) {
    int res = 1;
    while (n > 0) {
        if (n & 1) res = (i64) res * a % p;
        a = (i64) a * a % p;
        n >>= 1;
    }
    return res;
}

int nCk(int n, int k) {
    int res = 1;
    for (int i = 1; i <= n; ++i) res = (i64) res * i % mod;
    for (int i = 1; i <= k; ++i) res = (i64) res * Pow(i, mod - 2) % mod;
    for (int i = 1; i <= n - k; ++i) res = (i64) res * Pow(i, mod - 2) % mod;
    return res;
}

void solve() {
    int n;
    cin >> n;
    vector <int> w(n);
    for (int i = 0; i < n; ++i) cin >> w[i];
    
    int gr = n / 3;
    int ans = nCk(gr, gr / 2);
    for (int i = 0; i < n; i += 3) {
        vector <int> v = {w[i], w[i + 1], w[i + 2]};
        sort(v.begin(), v.end());

        if (v[0] == v[2]) {
            ans = (i64) ans * 3 % mod;
        } else if (v[0] == v[1]) {
            ans = (i64) ans * 2 % mod;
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