/**
 * author:      marcus06
 * created:     16-05-2026 20:41:01
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n, k;
    cin >> n >> k;
    vector <int> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];

    vector <vector <int>> blocks;
    for (int i = 0; i < n; ++i) {
        if (i == 0 || (a[i] != a[i - 1] && a[i] + a[i - 1] != k)) {
            blocks.emplace_back();
        }
        blocks.back().push_back(a[i]);
    }
    for (auto &x: blocks) {
        sort(x.begin(), x.end());
    }

    vector <vector <int>> dih;
    for (int i = 0; i < n; ++i) {
        if (i == 0 || (b[i] != b[i - 1] && b[i] + b[i - 1] != k)) {
            dih.emplace_back();
        }
        dih.back().push_back(b[i]);
    }
    for (auto &x: dih) {
        sort(x.begin(), x.end());
    }

    // cout << "BLOCKS" << '\n';
    // for (auto b: blocks) {
    //     for (auto v: b) cout << v << ' ';
    //     cout << '\n';
    // }
    // cout << "DIH: " << '\n';
    // for (auto d: dih) {
    //     for (auto v: d) cout << v << ' ';
    //     cout << '\n';
    // }
    cout << (blocks == dih ? "YES" : "NO") << '\n';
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