/**
 * author:      marcus06
 * created:     20-06-2026 10:32:33
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;
const i64 INF = i64(1e18) + 7;

void solve() {
    int n, Ax, Ay, Bx, By;
    cin >> n >> Ax >> Ay >> Bx >> By;
    vector <int> x(n), y(n);
    for (int i = 0; i < n; ++i) cin >> x[i];
    for (int i = 0; i < n; ++i) cin >> y[i];

    vector <int> x_coords = x;
    x_coords.push_back(Ax);
    x_coords.push_back(Bx);
    sort(x_coords.begin(), x_coords.end());
    x_coords.erase(unique(x_coords.begin(), x_coords.end()), x_coords.end());

    map <int, int> L, R;
    for (int i = 0; i < n; ++i) {
        if (L.count(x[i]) == 0) {
            L[x[i]] = y[i];
        } else {
            L[x[i]] = min(L[x[i]], y[i]);
        }
        if (R.count(x[i]) == 0) {
            R[x[i]] = y[i];
        } else {
            R[x[i]] = max(R[x[i]], y[i]);
        }
    }
    L[Ax] = R[Ax] = Ay;
    L[Bx] = R[Bx] = By;

    auto getPos = [&](int i, int j) -> int {
        return (j == 0 ? L[x_coords[i]] : R[x_coords[i]]);
    };
 
    int sz = siz(x_coords);
    vector <vector <i64>> dp(sz, vector <i64> (2, INF));
    dp[0][0] = dp[0][1] = 0;
    for (int i = 0; i + 1 < siz(x_coords); ++i) {
        for (int j = 0; j < 2; ++j) {
            int curPos = getPos(i, j);
            for (int k = 0; k < 2; ++k) {
                i64 dx = x_coords[i + 1] - x_coords[i];
                i64 dy = (i64) abs(curPos - getPos(i + 1, k ^ 1)) + abs(getPos(i + 1, k) - getPos(i + 1, k ^ 1));
                dp[i + 1][k] = min(dp[i + 1][k], dp[i][j] + dx + dy);
            }
        }
    }
    cout << min(dp[sz - 1][0], dp[sz - 1][1]) << '\n';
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