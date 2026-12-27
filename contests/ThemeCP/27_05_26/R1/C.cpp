/**
 * author:      marcus06
 * created:     27-05-2026 13:11:06
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n, k;
    cin >> n >> k;
    --k;
    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    int g = 0;
    for (auto x: a) g = gcd(g, x);

    vector <int> vals;
    for (int i = 1; i <= n; ++i) vals.push_back(g * i);
    if (n > 1) {
        vals.insert(vals.begin(), 0);
        vals.pop_back();
    }

    int ans = 0;
    for (int i = 0; i < siz(vals); ++i) {
        if (ans == vals[i]) {
            ans++;
        } else {
            int nxt = min(vals[i] - ans, k);
            ans += nxt;
            k -= nxt;
            if (ans == vals[i]) ++ans;
        }
    }
    ans += k;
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