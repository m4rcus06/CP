/**
 * author:      marcus06
 * created:     03-05-2026 21:59:15
**/
#include <bits/stdc++.h>
using namespace std;
using lli = long long;

void solve() {
    int n, f;
    cin >> n >> f;
    vector <int> k(n), l(n);
    for (int i = 0; i < n; ++i) {
        cin >> k[i] >> l[i];
    }

    vector <int> diff(n);
    for (int i = 0; i < n; ++i) {
        diff[i] = min(2 * k[i], l[i]) - min(k[i], l[i]);
    }

    vector <int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j) {
        return diff[i] > diff[j];
    });

    lli ans = 0;
    for (int i: ord) {
        if (f > 0) {
            ans += min(2 * k[i], l[i]);
        } else {
            ans += min(k[i], l[i]);
        }
        f--;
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