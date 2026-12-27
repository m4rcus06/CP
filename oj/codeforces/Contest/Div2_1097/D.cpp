/**
 * author:      marcus06
 * created:     06-05-2026 14:24:36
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

const int mod = 998244353;

using mint = mod_int<mod>;

struct fenwick_tree {
    int n;
    vector <int> t;

    fenwick_tree(int _n): n(_n) {
        t.resize(n + 5);
    }

    void update(int u, int value) {
        for (; u <= n; u += u & -u) t[u] += value;
    }

    int query(int u) {
        int res = 0;
        for (; u > 0; u -= u & -u) res += t[u];
        return res;
    }
};

void solve() {
    int n; cin >> n;
    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector vals(n, vector <lli> ());
    vector <lli> c;
    for (int i = 0; i < n; ++i) {
        int x; cin >> x;
        for (int j = 0; j < n; ++j) {
            vals[j].push_back((lli) a[j] * x);
            c.push_back((lli) a[j] * x);
        }
    }

    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());

    fenwick_tree ft(n * n);
    for (int i = 0; i < n; ++i) {
        for (auto &x: vals[i]) {
            x = lower_bound(c.begin(), c.end(), x) - c.begin() + 1;
            ft.update(x, 1);
        }
    }

    mint ans = 0;
    for (int i = 0; i < n; ++i) {
        for (auto x: vals[i]) {
            ft.update(x, -1);
        }
        mint add = 0;
        for (auto x: vals[i]) {
            add += ft.query(x - 1);
        }
        ans += add;
    }
    int inversion = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) inversion += (a[i] > a[j]);
    }
    ans -= mint(inversion) * n;

    for (int i = 1; i <= n - 2; ++i) ans *= i;

    for (int i = 1; i <= n; ++i) ans /= i;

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