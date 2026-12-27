/**
 * author:      marcus06
 * created:     09-09-2026 14:04:55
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
    int n, m, L;
    cin >> n >> m >> L;

    vector <int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    //my stupid ahh didn't read the constraint carefully
    vector <int> anger(m);
    int j = 0;
    for (int timer = 1; timer <= L; ++timer) {
        sort(anger.begin(), anger.end(), greater <int> ());
        while (j < n && a[j] < timer) j++;
        anger[min(m - 1, n - j)] += 1;
        sort(anger.begin(), anger.end(), greater <int> ());
        if (j < n && a[j] == timer) {
            anger[0] = 0;
        }
    }

    cout << *max_element(anger.begin(), anger.end()) << '\n';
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