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
using ld = long double;

void solve() {
    int n;
    ld L, W;
    cin >> n >> L >> W;
    W /= 2.0;

    vector <pair <ld, ld>> rgs;
    for (int i = 0; i < n; ++i) {
        ld x, r;
        cin >> x >> r;
        if (r < W) continue;
        ld d = sqrtl(r * r - W * W);
        rgs.push_back({x - d, x + d});
    }
    sort(rgs.begin(), rgs.end());

    int ans = 0;
    ld pos = 0;
    int i = 0;
    while (i < n && pos < L) {
        int j = i;
        ld mx = -1;
        while (j < n && rgs[j].first <= pos) {
            mx = max(mx, rgs[j].second);
            j++;
        }
        if (mx == -1) break;
        pos = mx;
        ans++;
        i = j;
    }

    cout << (pos >= L ? ans : -1) << '\n';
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
