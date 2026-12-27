/**
 * author:      marcus06
 * created:     31-05-2026 15:20:11
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())
#define BIT(x, i) (((x) >> (i)) & 1)

using i64 = long long;

template <int MOD>
struct mod_int {
    using lli = long long;
    int val;
    mod_int(lli v = 0) {
        v %= MOD;
        if (v < 0) v += MOD;
        val = (int) v;
    };

    mod_int& operator += (const mod_int& o) {
        val += o.val;
        if (val >= MOD) val -= MOD;
        return *this;
    }
    mod_int& operator -= (const mod_int& o) {
        val -= o.val;
        if (val < 0) val += MOD;
        return *this;
    }
    mod_int& operator *= (const mod_int& o) {
        val = (lli) val * o.val % MOD;
        return *this;
    }
    mod_int Pow(long long n) const {
        mod_int res = 1, a = *this;
        while (n > 0) {
            if (n & 1) res *= a;
            a *= a;
            n >>= 1;
        }
        return res;
    }
    mod_int inverse() const {
        assert(gcd(val, MOD) == 1);
        int a = val, b = MOD, x = 1, y = 0;
        while (b) {
            int q = a / b;
            a -= q * b; swap(a, b);
            x -= q * y; swap(x, y);
        }
        return mod_int(x);
    }
    mod_int& operator /= (const mod_int& o) {
        return *this *= o.inverse();
    }
    mod_int operator -() const {return mod_int(0) - val; }

    mod_int& operator ++() { return *this += 1; }
    mod_int operator ++(int) {mod_int temp = *this; ++*this; return temp; }
    mod_int& operator --() { return *this -= 1; }
    mod_int operator --(int) {mod_int temp = *this; --*this; return temp; }

    friend mod_int operator + (mod_int a, const mod_int& b) { return a += b; }
    friend mod_int operator - (mod_int a, const mod_int& b) { return a -= b; }
    friend mod_int operator * (mod_int a, const mod_int& b) { return a *= b; }
    friend mod_int operator / (mod_int a, const mod_int& b) { return a /= b; }

    bool operator == (const mod_int& o) const { return val == o.val; }
    bool operator != (const mod_int& o) const { return val != o.val; }
    bool operator < (const mod_int& o) const { return val < o.val; }
    bool operator > (const mod_int& o) const { return val > o.val; }
    bool operator <= (const mod_int& o) const { return val <= o.val; }
    bool operator >= (const mod_int& o) const { return val >= o.val; }

    friend istream& operator >> (istream& is, mod_int& a) {
        lli v; is >> v;
        a = mod_int(v);
        return is;
    }

    friend ostream& operator << (ostream& os, const mod_int& a) {
        return os << a.val;
    }
};  

const int mod = int(1e9) + 7;
using mint = mod_int <mod>;

void solve() {
    int n, m;
    cin >> n >> m;

    vector <bool> good(1 << n);
    good[0] = true;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (good[mask]) {
            for (int i = 0; i + 1 < n; ++i) {
                if (!BIT(mask, i) && !BIT(mask, i + 1)) {
                    good[mask | (1 << i) | (1 << (i + 1))] = true;
                }
            }
        }
    }

    int full_mask = (1 << n) - 1;
    vector dp(m + 1, vector <mint> (1 << n));
    dp[0][0] = 1;
    for (int i = 0; i < m; ++i) {
        for (int prv = 0; prv < (1 << n); ++prv) {
            int comp_prv = full_mask ^ prv;
            for (int nxt = comp_prv; ; nxt = (nxt - 1) & comp_prv) {
                int cur = full_mask ^ prv ^ nxt;
                if (good[cur]) dp[i + 1][nxt] += dp[i][prv];
                if (nxt == 0) break;
            }
        }
    }
    cout << dp[m][0] << '\n';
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