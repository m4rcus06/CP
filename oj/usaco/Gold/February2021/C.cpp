#include <bits/stdc++.h>
using namespace std;
using lli = long long;

int comp(int k, int d) {
    if (k < d) return 0;
    else if (k == d) return 1;
    else return 2;
}

void solve() {
    lli d, x, y; cin >> d >> x >> y;

    vector <lli> pw3(40);
    pw3[0] = 1;
    for (int i = 1; i < 40; ++i) pw3[i] = pw3[i - 1] * 3LL;

    //using digit-DP to compute the answer for (x, y) to (x + k, y + k) (0 <= k <= d) by placing each digit for k in ternary
    //build from least significant digit to most significant digit, keep track whether number k is lower / equal / greater than d
    //dp[i][compare][carry_x][carry_y]
    vector dp(3, vector (2, vector <lli> (2))), ndp(3, vector (2, vector <lli> (2)));
    dp[1][0][0] = 1;
    for (int i = 0; i < 40; ++i) {
        int digit_d = (d / pw3[i]) % 3;
        int digit_x = (x / pw3[i]) % 3;
        int digit_y = (y / pw3[i]) % 3;
        for (int cmp = 0; cmp < 3; ++cmp) {
            for (int cx = 0; cx < 2; ++cx) {
                for (int cy = 0; cy < 2; ++cy) {
                    for (int k = 0; k < 3; ++k) {
                        int nx = (digit_x + cx + k);
                        int ny = (digit_y + cy + k);
                        int nxt_digit_x = nx % 3, nxt_digit_y = ny % 3;
                        int nxt_cx = nx / 3, nxt_cy = ny / 3;
                        if ((nxt_digit_x % 2) != (nxt_digit_y % 2)) continue;

                        int nxt_cmp = cmp;
                        if (k > digit_d) nxt_cmp = 2;
                        if (k < digit_d) nxt_cmp = 0;
                        ndp[nxt_cmp][nxt_cx][nxt_cy] += dp[cmp][cx][cy];
                    }
                }
            }
        }

        swap(dp, ndp);
        for (int a = 0; a < 3; ++a) {
            for (int b = 0; b < 2; ++b) {
                for (int c = 0; c < 2; ++c) ndp[a][b][c] = 0;
            } 
        }
    }

    cout << dp[0][0][0] + dp[1][0][0] << '\n';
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
