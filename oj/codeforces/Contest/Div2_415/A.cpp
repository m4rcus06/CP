/**
 * author:      marcus06
 * created:     03-05-2026 21:48:48
**/
#include <bits/stdc++.h>
using namespace std;
using lli = long long;

void solve() {
    int n, k;
    cin >> n >> k;
    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    //assume we have x value, then the avg is multiplied by x
    //the score need to be at least k * (x - 1) + (x + 1) / 2
    int s = accumulate(a.begin(), a.end(), 0);
    int ans = 0;
    while (s < (k - 1) * n + (n + 1) / 2) {
        s += k;
        n++;
        ans++;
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