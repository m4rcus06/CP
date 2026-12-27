/**
 * author:      marcus06
 * created:     24-05-2026 19:25:06
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector a(2, vector <int> (n));
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> a[i][j];
            --a[i][j];
        }
    }

    vector <int> l_pre(n), r_pre(n);
    l_pre[0] = r_pre[0] = a[0][0];
    for (int i = 1; i < n; ++i) {
        l_pre[i] = min(l_pre[i - 1], a[0][i]);
        r_pre[i] = max(r_pre[i - 1], a[0][i]);
    }

    vector <int> l_suf(n), r_suf(n);
    l_suf[n - 1] = r_suf[n - 1] = a[1][n - 1];
    for (int i = n - 2; i >= 0; --i) {
        l_suf[i] = min(l_suf[i + 1], a[1][i]);
        r_suf[i] = max(r_suf[i + 1], a[1][i]);
    }

    vector addF(2 * n, vector <int> ()), remF(2 * n, vector <int> ());
    vector addS(2 * n, vector <int> ()), remS(2 * n, vector <int> ());
    for (int i = 0; i < n; ++i) {
        addF[r_pre[i]].push_back(i);
        remF[l_pre[i]].push_back(i);
        addS[r_suf[i]].push_back(i);
        remS[l_suf[i]].push_back(i);
    }

    vector <int> inF(n), inG(n);
    int cnt = 0;
    i64 ans = 0;
    for (int r = 0, l = 0; r < 2 * n; ++r) {
        for (auto x: addF[r]) {
            if (l <= l_pre[x]) {
                cnt += inG[x];
                inF[x] = true;
            }
        }
        for (auto x: addS[r]) {
            if (l <= l_suf[x]) {
                cnt += inF[x];
                inG[x] = true;
            }
        }

        while (cnt > 0) {
            ans += 2 * n - r;
            for (auto x: remS[l]) {
                if (inG[x]) {
                    cnt -= inF[x];
                    inG[x] = false;
                }
            }
            for (auto x: remF[l]) {
                if (inF[x]) {
                    cnt -= inG[x];
                    inF[x] = false;
                }
            }
            l++;
        }
    }
    cout << ans << '\n';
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