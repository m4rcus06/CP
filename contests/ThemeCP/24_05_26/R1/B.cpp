/**
 * author:      marcus06
 * created:     24-05-2026 20:14:25
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

int ask(int l, int r) {
    cout << "? " << l << ' ' << r << endl;
    int res; cin >> res;
    return res;
}

void solve() {
    int l = 0, r = 999;
    while (l < r) {
        int m1 = l + (r - l) / 3;
        int m2 = r - (r - l) / 3;

        int x = ask(m1, m2);
        if (m1 * m2 == x) {
            l = m2 + 1;
        } else if ((m1 + 1) * (m2 + 1) == x) {
            r = m1;
        } else {
            l = m1 + 1;
            r = m2;
        }
    }

    cout << "! " << l << endl;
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