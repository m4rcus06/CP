/**
 * author:      marcus06
 * created:     25-12-2026 13:54:03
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

    i64 ans = 0;
    map <array <i64, 3>, int> cnt;
    cnt[{0, 0, 0}] = 1;

    array <i64, 3> cur{};
    for (int i = 0; i < n; ++i) {
        char ops;
        cin >> ops;
        if (ops == 'T') {
            int x;
            cin >> x;
            cur[0] += x;
            cur[1] -= x;
        } else {
            swap(cur[0], cur[1]);
            cur[2] ^= 1;
        }
        ans += cnt[cur];
        cnt[cur]++;
    }
    cout << ans << '\n';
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