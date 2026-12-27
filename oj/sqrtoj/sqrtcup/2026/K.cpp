/**
 * author:      marcus06
 * created:     24-05-2026 13:36:02
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

template <int MOD>
struct mod_int {
    int val;
    mod_int(i64 v = 0) {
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
        val = (i64) val * o.val % MOD;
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
        i64 v; is >> v;
        a = mod_int(v);
        return is;
    }

    friend ostream& operator << (ostream& os, const mod_int& a) {
        return os << a.val;
    }
};
const int mod = int(1e9) + 7;
using mint = mod_int<mod>;

void solve() {
    int n, q;
    cin >> n >> q;
    vector <vector <int>> g(n);
    vector <int> par(n);
    for (int i = 1; i < n; ++i) {
        int p; cin >> p;
        --p;
        par[i] = p;
        g[p].push_back(i);
    }

    vector <int> depth(n);
    vector <vector <int>> layers(n);
    for (int i = 0; i < n; ++i) {
        for (auto j: g[i]) depth[j] = depth[i] + 1;
        layers[depth[i]].push_back(i);
    }

    //k-th ball: x + (k - 1) * y
    vector <pair <mint, mint>> f(n);
    f[0] = make_pair(1, 1);
    mint prod = 1;
    for (int i = 1; i < siz(layers); ++i) {
        for (int j = 0; j < siz(layers[i]); ++j) {
            int u = layers[i][j];
            int kth = lower_bound(g[par[u]].begin(), g[par[u]].end(), u) - g[par[u]].begin();

            mint x = f[par[u]].first + mint(kth) * f[par[u]].second;
            mint y = f[par[u]].second * siz(g[par[u]]);
            f[u] = make_pair(x, y);
        }
        prod *= siz(layers[i]);
    }

    // for (int i = 0; i < n; ++i) {
    //     cout << i + 1 << ' ' << f[i].first << ' ' << f[i].second << '\n';
    // }
    // cout << '\n';

    while (q--) {
        i64 m;
        int t;
        cin >> m >> t;
        --t;
        m %= mod;
        mint ans = f[t].first + mint(m - 1) * f[t].second;
        cout << ans << '\n';
    }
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