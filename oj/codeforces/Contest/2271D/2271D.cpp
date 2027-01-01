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
    int n, m, k;
    cin >> n >> m >> k;

    vector <pair <i64, i64>> events;
    for (int i = 0; i < n; i++) {
        i64 l, r;
        cin >> l >> r;

        events.push_back({l - m, 1});
        events.push_back({l, -1});
        events.push_back({r - m + 1, -1});
        events.push_back({r + 1, 1});
    }
    sort(events.begin(), events.end());

    i64 ans = -1;
    i64 lst = -1E18, slope = 0, cnt = 0;
    for (auto [x, d]: events) {
        if (slope == 0) {
            if (cnt == k) {
                ans = x;
            }
        } else if ((k - cnt) % slope == 0) {
            i64 y = lst + (k - cnt) / slope;
            if (y >= lst && y <= x) {
                ans = y;
            }
        }
        cnt += slope * (x - lst);
        slope += d;
        lst = x;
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
