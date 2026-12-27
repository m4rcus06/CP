/**
 * author:      marcus06
 * created:     02-09-2026 15:03:48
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
    int n, h;
    cin >> n >> h;

    vector <int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector <vector <int>> max(n, vector <int> (n));
    vector <vector <i64>> forward_sum(n, vector <i64> (n));
    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            max[i][j] = a[j];
            if (j > i) max[i][j] = std::max(max[i][j], max[i][j - 1]);

            forward_sum[i][j] = h - max[i][j];
            if (j > i) forward_sum[i][j] += forward_sum[i][j - 1];
        }
    }

    vector <vector <i64>> backward_sum(n, vector <i64> (n));
    for (int i = n - 1; i >= 0; --i) {
        for (int j = i; j >= 0; --j) {
            backward_sum[j][i] = h - max[j][i];
            if (j < i) backward_sum[j][i] += backward_sum[j + 1][i];
        }
    }

    i64 ans = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = n - 1; j >= i; --j) {
            i64 cur = 0;
            if (i > 0) cur += backward_sum[0][i - 1];
            if (j + 1 < n) cur += forward_sum[j + 1][n - 1];

            int l = i, r = j + 1;
            while (r - l > 1) {
                int mid = (l + r) / 2;
                if (max[i][mid] <= max[mid][j]) {
                    l = mid;
                } else {
                    r = mid;
                }
            }

            if (l < j) ans = std::max(ans, cur + forward_sum[i][l] + backward_sum[l + 1][j]);
            else ans = std::max(ans, cur + forward_sum[i][l]);
            if (l > i) ans = std::max(ans, cur + forward_sum[i][l - 1] + backward_sum[l][j]);
            else ans = std::max(ans, cur + backward_sum[l][j]);
        }
    }
    cout << ans << '\n';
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