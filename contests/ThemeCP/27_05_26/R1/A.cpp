/**
 * author:      marcus06
 * created:     27-05-2026 12:21:21
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n; cin >> n;
    string s; cin >> s;

    priority_queue <int, vector <int>, greater <int>> single, discount;
    i64 ans = 0;
    for (int i = 0; i < n; ++i) {
        if (s[i] == '1') {
            if (!single.empty()) {
                single.pop();
                discount.push(i + 1);
            } else if (!discount.empty()) {
                ans += discount.top();
                single.push(discount.top());
                discount.pop();
                discount.push(i + 1);
            } else {
                single.push(i + 1);
                ans += i + 1;
            }
        } else {
            single.push(i + 1);
            ans += i + 1;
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