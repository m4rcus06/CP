/**
 * author:      marcus06
 * created:     07-11-2026 22:44:31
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

void gen(vector <int> a) {
    int n = siz(a);
    int res = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        set <int> s;
        for (int i = 0; i < n; ++i) {
            if (mask >> i & 1) s.insert(a[i]);
        }

        int unstable = 0;
        for (int x: s) {
            int cnt = s.count(x + 1) + s.count(x + 2) + s.count(x + 3);
            if (cnt != 2) unstable++;
        }

        if (unstable <= 2) {
            cout << "current: " << ++res << " " << unstable << endl;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) cout << a[i] << " ";
            }
            cout << "\n";
        }
    }
}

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

bool stable(int x, int y, int z) {
    return (y - x <= 3) + (z - x <= 3) == 2;
}

void solve() {
    int n;
    cin >> n;

    vector <int> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    vector mem(n + 1, vector (4, vector <mint> (4)));
    vector vis(n + 1, vector (4, vector <bool> (4)));
    auto dp = [&](this const auto &self, int x, int u, int v) -> mint {
        if (x <= 1) return 0;

        if (vis[x][u][v]) return mem[x][u][v];
        vis[x][u][v] = true;

        int d = a[x] - a[x - 1];
        mint &res = mem[x][u][v];
        if (stable(a[x - 1], a[x - 1] + d, a[x - 1] + d + u) && !(d == 1 && u == 1 && v == 1)) {
            res += 1 + self(x - 1, d, u);
        }

        if (x > 2) {
            d = a[x] - a[x - 2];
            if (stable(a[x - 2], a[x - 2] + d, a[x - 2] + d + u) && !(d == 1 && u == 1 && v == 1)) {
                res += 1 + self(x - 2, d, u);
            }
        }
        return res;
    };

    mint ans = 0;
    for (int i = n - 1; i >= 1; --i) {
        //choose i and i + 1
        if (i > 1 && stable(a[i - 1], a[i], a[i + 1])) ans += 1 + dp(i - 1, a[i] - a[i - 1], a[i + 1] - a[i]);
        if (i > 2 && stable(a[i - 2], a[i], a[i + 1])) ans += 1 + dp(i - 2, a[i] - a[i - 2], a[i + 1] - a[i]);

        if (i + 2 <= n) {
            if (i > 1 && stable(a[i - 1], a[i], a[i + 2])) ans += 1 + dp(i - 1, a[i] - a[i - 1], a[i + 2] - a[i]);
            if (i > 2 && stable(a[i - 2], a[i], a[i + 2])) ans += 1 + dp(i - 2, a[i] - a[i - 2], a[i + 2] - a[i]);
        }
    }
    ans += n;
    ans += mint(n) * (n - 1) / 2;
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