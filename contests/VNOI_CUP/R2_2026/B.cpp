/**
 * author:      marcus06
 * created:     30-05-2026 20:44:34
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n; cin >> n;
    vector <int> color(n + 1);

    int k = 1;
    color[1] = 1;
    for (int i = 1; i <= n; ++i) {
        for (int j = 2 * i; j <= n; j += i) color[j] = color[i] + 1;
        k = max(k, color[i]);
    }

    cout << k << '\n';
    for (int i = 1; i <= n; ++i) cout << color[i] << ' ';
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