/**
 * author:      marcus06
 * created:     03-05-2026 22:17:23
**/
#include <bits/stdc++.h>
using namespace std;
using lli = long long;

void solve() {
    int n, k;
    cin >> n >> k;

    if (n == 2) {
        cout << "2 1 2" << endl;
        return;
    }

    auto ask = [&](int x, int y) -> string {
        if (x < 1) return "NIE";
        if (y > n) return "TAK";
        cout << "1 " << x << ' ' << y << endl;
        string res; cin >> res;
        return res;
    };

    //it likely returns dish from left;
    auto get = [&](int l, int r) -> int {
        if (l > r) return -1;
        while (r - l > 1) {
            int mid = (l + r) >> 1;
            if (ask(mid, mid + 1) == "TAK") {
                r = mid;
            } else {
                l = mid;
            }
        }
        return r;
    };

    //find first dih
    pair <int, int> ans = {-1, -1};
    auto out = [&]() {
        cout << "2 " << ans.first << ' ' << ans.second << endl;
    };

    ans.first = get(0, n);
    if (ask(n, ans.first) == "TAK") ans.second = n;
    int x = get(0, ans.first - 1);
    int y = get(ans.first, n);
    if (x > 0 && ask(x, ans.first) == "TAK") ans.second = x;
    if (y <= n && ask(y, ans.first) == "TAK") ans.second = y;
    out();
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#endif

    int tt = 1;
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