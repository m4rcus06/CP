/**
 * author:      marcus06
 * created:     20-06-2026 10:56:19
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;
const i64 INF = i64(1e18) + 7;

void solve() {
    int n, y;
    cin >> n >> y;
    vector <int> c(n);
    for (int i = 0; i < n; ++i) cin >> c[i];
    int mx = *max_element(c.begin(), c.end());
    mx = max(2, mx);

    vector <int> cnt(mx + 1);
    for (auto x: c) cnt[x]++;

    vector <int> sum_freq(mx + 1);
    for (int i = 1; i <= mx; ++i) sum_freq[i] = sum_freq[i - 1] + cnt[i];

    i64 ans = -INF;
    for (int x = 2; x <= mx; ++x) {
        //[1, x] -> 1
        //[x + 1, 2x] -> 2
        //...
        //[(k - 1)x + 1, k] -> k
        int need = n;
        i64 profit = 0;
        int coeff = 0;
        for (int j = 1; j <= mx; j += x) {
            int l = j, r = min(mx, j + x - 1);
            int freq = sum_freq[r] - sum_freq[l - 1];
            coeff++;
            need -= min(freq, cnt[coeff]);
            profit += (i64) coeff * freq;
        }
        ans = max(ans, profit - (i64) need * y);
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