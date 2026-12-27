/**
 * author:      marcus06
 * created:     20-06-2026 10:29:52
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    i64 b, c, d;
    cin >> b >> c >> d;

    i64 a = 0;
    for (int bit = 63; bit >= 0; --bit) {
        int bit_b = (b >> bit) & 1;
        int bit_c = (c >> bit) & 1;
        int bit_d = (d >> bit) & 1;
        
        bool fail = true;
        for (int x = 0; x < 2; ++x) {
            if (((x | bit_b) ^ (x & bit_c)) == bit_d) {
                a |= i64(x) << bit;
                fail = false;
                break;
            } 
        }
        if (fail) {
            cout << -1 << '\n';
            return;
        }
    }

    cout << a << '\n';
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