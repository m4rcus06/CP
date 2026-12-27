/**
 * author:      marcus06
 * created:     20-06-2026 11:55:22
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n; cin >> n;
    string s; cin >> s;
    
    int sum = 0;
    int cnt = 0;
    for (int i = n - 1; i >= 0; --i) {
        if (s[i] == '(') {
            cnt++;
        } else {
            if (cnt >= 2) {
                cout << n - 2 << '\n';
                return;
            }
        }
    }
    cout << -1 << '\n';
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