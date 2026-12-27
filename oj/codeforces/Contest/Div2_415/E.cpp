/**
 * author:      marcus06
 * created:     05-05-2026 15:16:43
**/
#include <bits/stdc++.h>
using namespace std;
using lli = long long;

template <int MOD>
struct mod_int {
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
using mint = mod_int<mod>;

mint cnt[31][2][2][2], dp[31][2][2][2];
bool vis[31][2][2][2];
mint f(int i, int tx, int ty, int tk, int x, int y, int k) {
    if (i < 0) return 1;
    if (vis[i][tx][ty][tk]) return cnt[i][tx][ty][tk];
    vis[i][tx][ty][tk] = true;

    mint& res = cnt[i][tx][ty][tk];
    res = 0;
    int bound_x = (tx ? (x >> i) & 1 : 1);
    int bound_y = (ty ? (y >> i) & 1 : 1);
    int bound_k = (tk ? (k >> i) & 1 : 1);
    for (int xv = 0; xv <= bound_x; ++xv) {
        for (int yv = 0; yv <= bound_y; ++yv) {
            int bit = xv ^ yv;
            if (bit <= bound_k) {
                int X = tx & (xv == bound_x), Y = ty & (yv == bound_y), Z = tk & (bit == bound_k);
                mint nxt = f(i - 1, X, Y, Z, x, y, k);
                res += nxt;
                dp[i][tx][ty][tk] += mint(lli(bit) << i) * nxt;
                if (i > 0) dp[i][tx][ty][tk] += dp[i - 1][X][Y][Z];
            }
        }
    }
    return res;
}

mint calc(int x, int y, int k) {
    memset(vis, 0, sizeof vis);
    memset(cnt, 0, sizeof cnt);
    memset(dp, 0, sizeof dp);
    f(30, 1, 1, 1, x, y, k);
    return dp[30][1][1][1] + cnt[30][1][1][1];
}

void solve() {
    int x, y, u, v, k;
    cin >> x >> y >> u >> v >> k;
    --x, --y, --u, --v, --k;

    mint ans = calc(u, v, k);
    if (x > 0) ans -= calc(x - 1, v, k);
    if (y > 0) ans -= calc(u, y - 1, k);
    if (x > 0 && y > 0) ans += calc(x - 1, y - 1, k);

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