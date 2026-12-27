/**
 * author:      marcus06
 * created:     07-11-2026 21:43:46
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

void solve() {
    int n;
    cin >> n;

    auto ask = [&](int l, int r) -> int {
        cout << "? " << l << " " << r << endl;
        int res;
        cin >> res;
        return res;
    };

    int all = ask(1, n);
    if (all == n || all == 0) {
        cout << "! NO" << endl;
        return;
    }

    if (ask(1, all) != all) {
        cout << "! YES" << endl;
        return;
    }
    cout << "! NO" << endl;
}

int main() {
    //cin.tie(0)->sync_with_stdio(0);

    int tt = 1;
    cin >> tt;
    while (tt--) {
        solve();
    }

    return 0;
}