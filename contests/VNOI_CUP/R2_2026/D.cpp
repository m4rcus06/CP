/**
 * author:      marcus06
 * created:     30-05-2026 21:51:42
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

bool check(const vector <int> &a) {
    int fail = 0;
    int p = 0;
    for (int i = 0; i + 1 < siz(a); ++i) {
        if (p) {
            if (a[i] >= a[i + 1]) {
                fail++;
                break;
            }
        } else {
            if (a[i] <= a[i + 1]) {
                fail++;
                break;
            }
        }
        p ^= 1;
    }

    p = 1;
    for (int i = 0; i + 1 < siz(a); ++i) {
        if (p) {
            if (a[i] >= a[i + 1]) {
                fail++;
                break;
            }
        } else {
            if (a[i] <= a[i + 1]) {
                fail++;
                break;
            }
        }
        p ^= 1;
    }
    return fail < 2;
}

void solve() {
    int n; cin >> n;
    vector <int> v(n);
    for (int i = 0; i < n; ++i) cin >> v[i];

    vector <int> a, b;
    for (int mask = 0; mask < (1 << n); ++mask) {
        for (int i = 0; i < n; ++i) {
            if ((mask >> i) & 1) {
                a.push_back(v[i]);
            } else {
                b.push_back(v[i]);
            }
        }

        if (check(a) && check(b)) {
            cout << "YES" << '\n';
            for (int i = 0; i < n; ++i) {
                cout << ((mask >> i) & 1) + 1 << ' ';
            }
            cout << '\n';
            return;
        }
        a.clear();
        b.clear();
    }
    cout << "NO" << '\n';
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