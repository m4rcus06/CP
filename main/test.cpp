/**
 * author:      marcus06
 * created:     21-09-2026 22:34:14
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

const int N = 2e5 + 5;

int lp[N];
vector <int> primes;
void sieve() {
    for (int i = 2; i < N; ++i) {
        if (lp[i] == 0) {
            primes.push_back(i);
            lp[i] = i;
        }
        for (int j = 0; primes[j] * i < N; j++) {
            lp[i * primes[j]] = primes[j];
            if (primes[j] == lp[i]) break;
        }
    }
}

void solve() {
    int n, k;
    cin >> n >> k;

    vector <int> a(n);
    iota(a.begin(), a.end(), 1);

    vector <i64> dp(n + 1, 1E18);
    for (int i = 0; i <= k; ++i) {
        dp[i] = 0;
    }
    for (int i = k + 1; i <= n; ++i) {
        int v = i;
        while (v > 1) {
            dp[i] = min(dp[i], dp[i / lp[v]] * lp[v] + 1);
            v /= lp[v];
        }
    }
    cout << *max_element(dp.begin(), dp.end()) << '\n';

    i64 ans = 0;
    for (auto x: a) ans += dp[x];
    cout << ans << '\n';
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    sieve();
    int tt = 1;
    cin >> tt;
    while (tt--) {
        solve();
    }

    return 0;
}