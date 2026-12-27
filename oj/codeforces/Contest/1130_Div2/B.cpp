/**
 * author:      marcus06
 * created:     09-11-2026 12:53:32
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

    string s0, s1;
    cin >> s0 >> s1;

    int x = count(s0.begin(), s0.end(), 'f');
    int y = count(s1.begin(), s1.end(), 'f');

    cout << (x + y) % 2 << '\n';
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