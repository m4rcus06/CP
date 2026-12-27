/**
 * author:      marcus06
 * created:     07-11-2026 22:07:28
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

    vector <int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    auto feasible = [&](int mid) -> bool {
        vector <int> d(n - 1);
        for (int i = 0; i + 1 < n; ++i) d[i] = a[i + 1] - a[i];

        vector <int> pos;
        for (int i = 0; i + 1 < n; ++i) {
            if (abs(d[i]) > mid) pos.push_back(i);
        }
        
        if (siz(pos) > 2) return false;
        if (siz(pos) == 2) {
            int x = pos[0], y = pos[1];
            d[x] += 2 * a[y] - a[x + 1];
            d[y] += a[y] - 2 * a[x + 1];
            for (int j = x + 1; j < y; ++j) d[j] *= 2;

            int mx = 0;
            for (auto v: d) mx = max(mx, abs(v));
            return mx <= mid;
        }

        if (pos.empty()) return true;

        int x = pos[0];
        int r = x;
        while (r + 1 + 1 < n && abs(2 * d[r + 1]) <= mid) r++;

        //can perform [x + 1, r]
        for (int i = x + 1; i <= r + 1; ++i) {
            int new_left = d[x] + 2 * a[i] - a[x + 1];
            int new_right = (i + 1 < n ? d[i] + a[i] - 2 * a[x + 1] : 0);
            if (abs(new_left) <= mid && abs(new_right) <= mid) return true; 
        }
        
        int l = x;
        while (l > 0 && abs(2 * d[l - 1]) <= mid) l--;

        //can perform [l, x]
        for (int i = x; i >= l; --i) {
            int new_left = (i > 0 ? d[i - 1] + 2 * a[x] - a[i] : 0);
            int new_right = d[x] + a[x] - 2 * a[i];

            if (abs(new_left) <= mid && abs(new_right) <= mid) return true;
        }
        return false;
    };

    int l = -1, r = *max_element(a.begin(), a.end());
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