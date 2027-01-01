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
    int n, m, x, y;
    cin >> n >> m >> x >> y;

    if (x == 1 || x == n || y == 1 || y == m) {
        cout << "Alice" << '\n';
        return;
    }

    int tot = n * m;
    cout << (tot % 2 == 0 ? "Alice" : "Bob") << '\n';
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
