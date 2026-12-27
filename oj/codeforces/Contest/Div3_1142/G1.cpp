/**
 * author:      marcus06
 * created:     23-12-2026 00:15:25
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
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector <int> b(n - 2);
    for (int i = 0; i < n - 2; ++i) cin >> b[i];

    for (int first = -n; first <= n; ++first) {
        //d[0] = first
        vector <i64> aux = {first};
        for (int i = 0; i < n - 2; ++i) aux.push_back(aux.back() + b[i]);
        for (int i = 1; i < siz(aux); ++i) aux[i] += aux[i - 1];

        int mini = *min_element(aux.begin(), aux.end());

        vector <i64> perm = {(mini > 0 ? 1 : 1 - mini)};
        for (int i = 0; i < siz(aux); ++i) perm.push_back(perm[0] + aux[i]);

        vector <bool> seen(n + 1);
        bool ok = true;
        for (int x: perm) {
            if (x < 1 || x > n || seen[x]) {
                ok = false;
                break;
            }
            seen[x] = true;
        }

        if (ok) {
            for (int x: perm) cout << x << ' ';
            cout << '\n';
            return;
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