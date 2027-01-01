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
    mod_int power(long long n) const {
        mod_int res = 1, a = *this;
        while (n > 0) {
            if (n & 1) res *= a;
            a *= a;
            n >>= 1;
        }
        return res;
    }
    mod_int inverse() const {
        int a = val, b = MOD, x = 1, y = 0;
        while (b) {
            int q = a / b;
            a -= q * b; swap(a, b);
            x -= q * y; swap(x, y);
        }
        assert(a == 1);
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

const int MOD = 998244353;
using mint = mod_int<MOD>;

void solve() {
    int n, k, m;
    cin >> n >> k >> m;

    
    mint ans = 1;
    for (int i = 1; i <= n; ++i) ans *= (m - i + 1);

    vector <vector <mint>> dp(k + 1, vector <mint> (n + 1));
    dp[n][n] = ans;
    for (int i = n; i <= k; ++i) {
        for (int j = n; j > 0; --j) {
            if (i < k) dp[i + 1][j] += dp[i][j] * (m - j + 1);
            dp[i][j - 1] += dp[i][j];
        }
    }
    cout << dp[k][0] << '\n';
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
