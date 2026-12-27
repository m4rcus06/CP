/**
 * author:      marcus06
 * created:     24-05-2026 11:43:47
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n; cin >> n;
    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector <int> less, equal, great;
    for (int i = 0; i < n; ++i) {
        char c; cin >> c;
        if (c == '<') less.push_back(a[i]);
        if (c == '=') equal.push_back(a[i]);
        if (c == '>') great.push_back(a[i]);
    }
    sort(less.begin(), less.end());
    sort(equal.begin(), equal.end());
    sort(great.begin(), great.end());

    vector <int> test_val;
    for (auto x: less) {
        test_val.push_back(x);
        test_val.push_back(x - 1);
    }
    for (auto x: equal) {
        test_val.push_back(x);
    }
    for (auto x: great) {
        test_val.push_back(x);
        test_val.push_back(x + 1);
    }
    sort(test_val.begin(), test_val.end());
    test_val.erase(unique(test_val.begin(), test_val.end()), test_val.end());

    auto count_good = [&](int v) -> int {
        if (v == 0 || v > int(1e9)) return 0;
        int res = 0;
        res += less.end() - upper_bound(less.begin(), less.end(), v);
        res += lower_bound(great.begin(), great.end(), v) - great.begin();
        res += upper_bound(equal.begin(), equal.end(), v) - lower_bound(equal.begin(), equal.end(), v);
        return res;
    };

    int ans = n;
    for (auto v: test_val) ans = min(ans, n - count_good(v));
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