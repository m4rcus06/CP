/**
 * author:      marcus06
 * created:     24-05-2026 21:07:36
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;
const int mod = int(1e6) + 3;
const int N = int(1e6) + 69;

int fast_pow(int a, int n, int p) {
    int res = 1;
    while (n > 0) {
        if (n & 1) res = (i64) res * a % p;
        a = (i64) a * a % p;
        n >>= 1;
    }
    return res;
}

int fac[2 * N];
void preprocess() {
    fac[0] = 1;
    for (int i = 1; i < N; ++i) fac[i] = (i64) fac[i - 1] * i % mod;
}

void solve() {
    int n; cin >> n;
    vector <int> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];

    i64 minOps = i64(1e18) + 7;
    int bestK = -1;
    for (int k = 0; k < 20; ++k) {
        //try to make a[i] == (b[i] >> k)
        bool fail = false;
        for (int i = 0; i < n; ++i) {
            if ((b[i] >> k) < a[i]) fail = true;
        }

        if (fail) continue;
        i64 ops = k;
        for (int i = 0; i < n; ++i) {
            ops += (b[i] >> k) - a[i];
            ops += __builtin_popcount(b[i] & ((1 << k) - 1));
        }

        if (minOps > ops) {
            bestK = k;
            minOps = ops;
        }
    }

    // we must make a[i] == (b[i] >> bestK) before doing any *2 operation on array A
    // we have (b[i] >> bestK) - a[i] type 1 operation for each i
    // # of ways to rearrange the operation orders -> multinomial coeff
    int ways = 1;
    i64 s = 0;
    for (int i = 0; i < n; ++i) {
        int add = (b[i] >> bestK) - a[i];
        s += add;
        ways = (i64) ways * fast_pow(fac[add], mod - 2, mod) % mod;
    }

    if (s >= mod) {
        cout << minOps << ' ' << 0 << '\n';
        return;
    }
    ways = (i64) ways * fac[s] % mod;

    // for each bits, count the # of ways to rearrange type 1 operation orders
    // it is cnt! for each bits
    for (int bits = 0; bits < bestK; ++bits) {
        int cnt = 0;
        for (int i = 0; i < n; ++i) cnt += (b[i] >> bits) & 1;
        ways = (i64) ways * fac[cnt] % mod;
    }

    cout << minOps << ' ' << ways << '\n';
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#endif

    preprocess();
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