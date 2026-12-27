/**
 * author:      marcus06
 * created:     27-12-2026 10:43:30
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

int ask(int i, int j) {
    cout << "? " << i << ' ' << j << endl;
    int res;
    cin >> res;
    return res;
}

void solve() {
    int n;
    cin >> n;

    vector <int> small, large;
    for (int i = 2; i <= n; ++i) {
        if (ask(1, i)) large.push_back(i);
        else small.push_back(i);
    }

    //p[1] + p[i] > n for every other i so p[1] must be n
    if (small.empty()) {
        cout << "! " << 1 << endl;
        return;
    }

    //only one i exist, which mean p[1] = 1 and p[i] = n
    if (siz(large) == 1) {
        cout << "! " << large[0] << endl;
        return;
    }

    int j = 0;
    for (int x: large) {
        //if p[x] is not n then it must stop when p[small[j]] == 1
        //otherwise it will go through
        while (j < siz(small) && ask(x, small[j]) == 1) j++;
        if (j == siz(small)) {
            cout << "! " << x << endl;
            return;
        }
    }
    assert(false);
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