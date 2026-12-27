/**
 * author:      marcus06
 * created:     09-11-2026 13:01:01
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
    int n, x;
    cin >> n >> x;

    vector <int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    auto feasible = [&](int mid) -> bool {
        vector <int> color(n);
        for (int i = 0; i + 1 < n; ++i) {
            if (a[i + 1] - a[i] <= mid) {
                color[i] = color[i + 1] = 1;
            }
        }

        int need = 0;
        for (int i = 0; i + 1 < n; ++i) {
            if (color[i] == 0 && color[i + 1] == 0) {
                int d = a[i + 1] - a[i];
                if ((d + 1) / 2 <= mid) {
                    color[i] = color[i + 1] = 1;
                } else {
                    color[i] = 1;
                }
                need++;
            }
        }

        for (int i = 0; i < n; ++i) {
            if (color[i] == 0) need++;
        }

        return need <= x;
    };

    int l = 0, r = int(1e9) + 1;
    while (r - l > 1) {
        int mid = (l + r) >> 1;

        if (feasible(mid))
            r = mid;
        else
            l = mid;
    }
    cout << r << '\n';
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