/**
 * author:      marcus06
 * created:     30-05-2026 20:49:04
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

string ask(int u, int v) {
    cout << "? " << u << ' ' << v << endl;
    string res; cin >> res;
    return res;
}

void solve() {
    int n; cin >> n;

    stack <int> alive;
    for (int i = 1; i <= n; ++i) alive.push(i);

    int cnt = 0;
    while (siz(alive) > 1) {
        int x = alive.top(); alive.pop();
        int y = alive.top(); alive.pop();

        cnt++;
        if (ask(x, y) == "True!") {
            alive.push(x);
        } else {
            alive.push(y);
        }
    }

    if (siz(alive) == 0) {
        cout << "! FRIENDLY" << endl;
    } else {
        assert(siz(alive) == 1);
        int u = alive.top();
        bool fail = false;
        for (int i = 1; i <= n; ++i) {
            if (i == u) continue;
            cnt++;
            if (ask(u, i) == "False!") {
                fail = true;
                break;
            }
            cnt++;
            if (ask(i, u) == "True!") {
                fail = true;
                break;
            }
        }

        if (fail) {
            cout << "! FRIENDLY" << endl;
        } else {
            cout << "! " << u << endl;
        }
    }
    assert(cnt <= 3 * n);
}

int main() {
    // std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#endif

    int tt = 1;
    cin >> tt;
    while (tt--) {
        solve();
    }

#ifdef LOCAL
    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
    std::cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n";
#endif
    return 0;
}