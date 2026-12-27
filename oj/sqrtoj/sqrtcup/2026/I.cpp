/**
 * author:      marcus06
 * created:     24-05-2026 12:36:38
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

int cnt = 0;
int ask(i64 l, i64 r) {
    ++cnt;
    cout << "? " << l << ' ' << r << endl;
    int res; cin >> res;
    return res;
}

i64 search(i64 l, i64 r) {
    if (l == r) return l;
    i64 mid = (l + r) >> 1;
    ++cnt;
    if (ask(l, mid) == 1) return search(l, mid);
    return search(mid + 1, r);
}

void solve() {
    cnt = 0;
    i64 l = 1, r = i64(1e10) - 1;
    while (l < r) {
        i64 mid = (l + r) >> 1;
        int first = ask(l, mid);
        if (first == 1) break;
        if (first == 2) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }

    i64 mid = (l + r) >> 1;
    i64 x = search(l, mid);
    i64 y = search(mid + 1, r);

    cout << "! " << x << ' ' << y << endl;
    int ok; cin >> ok;
    assert(ok == 1);
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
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