/**
 * author:      marcus06
 * created:     27-12-2026 14:02:28
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

#ifdef LOCAL
#include "debug.h"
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

struct Block {
    vector <i64> a, sorted;
    i64 lazy = 0;

    void add_back(int x) {
        a.push_back(x);
    }

    void rebuild() {
        sorted = a;
        sort(sorted.begin(), sorted.end());
    }

    void addAll(int x) {
        lazy += x;
    }

    void addPartial(int l, int r, int x) {
        for (int i = l; i <= r; ++i) a[i] += x;
        rebuild();
    }

    int countAll(i64 x) {
        return upper_bound(sorted.begin(), sorted.end(), x - lazy) - lower_bound(sorted.begin(), sorted.end(), x - lazy);
    }

    int countPartial(int l, int r, i64 x) {
        int res = 0;
        for (int i = l; i <= r; i++) res += (a[i] + lazy <= x);
        return res;
    }
};

void solve() {
    int n;
    cin >> n;

    const int B = 250;

    vector <Block> blocks(n / B + 1);
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        blocks[i / B].add_back(x);
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tt = 1;
    while (tt--) {
        solve();
    }

    return 0;
}