/**
 * author:      marcus06
 * created:     02-09-2026 14:42:28
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

#ifdef LOCAL
#include </home/marcus06/CP/Library/debug.h>
#else
#define debug(...)
#endif

using i64 = long long;
using u64 = unsigned long long;

const int LIM = 2E4;

void solve() {
    int p, q;
    cin >> p >> q;

    int K = p + 2 * q;
    for (int n = 1; n <= min(K - 1, LIM); ++n) {
        if ((K - n) % (2 * n + 1) == 0 && n < K) {
            int m = (K - n) / (2 * n + 1);
            
            int ver = n * (m + 1), hor = (n + 1) * m;
            if (min(ver, hor) >= q) {
                cout << n << ' ' << m << '\n';
                return;
            }
        } 
    }
    cout << -1 << '\n';
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tt = 1;
    cin >> tt;
    while (tt--) {
        solve();
    }

    return 0;
}