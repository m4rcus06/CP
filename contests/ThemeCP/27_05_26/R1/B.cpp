/**
 * author:      marcus06
 * created:     27-05-2026 12:51:16
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n; cin >> n;

    vector <int> ans(2 * n);
    vector <bool> found(2 * n);
    auto rangeAsk = [&](int l, int r) -> int {
        if (l > r) swap(l, r);
        vector <int> v;
        for (int i = l; i <= r; ++i) {
            if (found[i] == false) v.push_back(i + 1);
        }

        cout << "? " << siz(v) << ' ';
        for (auto x: v) cout << x << ' ';
        cout << endl;
        int res; cin >> res;
        return res;
    };

    for (int i = 0; i < 2 * n; ++i) {
        int x = rangeAsk(0, i);
        if (x != 0) {
            found[i] = true;
            ans[i] = x;
        }
    }
    
    found.assign(2 * n, 0);
    for (int i = 2 * n - 1; i >= 0; --i) {
        if (ans[i] != 0) continue;
        int x = rangeAsk(i, 2 * n - 1);
        if (x != 0) {
            found[i] = true;
            ans[i] = x;
        }
    }

    cout << "! ";
    for (auto x: ans) cout << x << ' ';
    cout << endl;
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