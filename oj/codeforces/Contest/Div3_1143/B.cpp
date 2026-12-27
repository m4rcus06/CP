/**
 * author:      marcus06
 * created:     25-12-2026 13:01:29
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
    int n, m;
    cin >> n >> m;

    vector <string> s(n);
    for (int i = 0; i < n; ++i) {
        cin >> s[i];
    }

    vector <pair <int, int>> bricks;
    for (int i = 0; i < n; ++i) {
        int cnt = count(s[i].begin(), s[i].end(), '#');
        bricks.push_back({cnt, i});
    }
    sort(bricks.begin(), bricks.end());

    for (int i = 0; i + 1 < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (s[bricks[i].second][j] == '#' && s[bricks[i + 1].second][j] == '.') {
                cout << "NO" << '\n';
                return;
            }
        }
    }
    cout << "YES" << '\n';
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