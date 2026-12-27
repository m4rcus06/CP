/**
 * author:      marcus06
 * created:     04-06-2026 11:59:58
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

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

template <typename T>
class fenwick_tree {
    int n;
    vector <T> t;
public:
    fenwick_tree() {}
    fenwick_tree(int _n): n(_n), t(_n + 1) {}
    void update(int u, T value) {
        for (; u <= n; u += u & -u) t[u] += value;
    }
    T query(int u) {
        T res{};
        for (; u > 0; u -= u & -u) res += t[u];
        return res;
    }
};

const int mod = 1000000007;
using mint = mod_int <mod>;

void solve() {
    int N, M, K;
    cin >> N >> M >> K;

    vector a(N + 1, vector <int> (M + 1));
    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= M; ++j) cin >> a[i][j];
    }

    vector colPos(K + 1, vector <int> ());
    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= M; ++j) {
            colPos[a[i][j]].push_back(j);
            colPos[a[i][j]].push_back(j - 1);
        }
    }
    for (int i = 1; i <= K; ++i) {
        if (colPos[i].empty()) continue;
        colPos[i].push_back(0);
        sort(colPos[i].begin(), colPos[i].end());
        colPos[i].erase(unique(colPos[i].begin(), colPos[i].end()), colPos[i].end());
    }

    auto getIdx = [&](int x, int value) -> int {
        return lower_bound(colPos[value].begin(), colPos[value].end(), x) - colPos[value].begin();
    };

    vector <fenwick_tree <mint>> fenw(K + 1);
    fenw[0] = fenwick_tree <mint>(M + 1);
    for (int i = 1; i <= K; ++i) fenw[i] = fenwick_tree <mint>(siz(colPos[i]));

    vector dp(N + 1, vector <mint> (M + 1));
    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= M; ++j) {
            int c = a[i][j];
            dp[i][j] = fenw[0].query(j - 1) - fenw[c].query(getIdx(j - 1, c));
        }
        dp[1][1] = 1;
        for (int j = 1; j <= M; ++j) {
            int c = a[i][j];
            fenw[c].update(getIdx(j, c), dp[i][j]);
            fenw[0].update(j, dp[i][j]);
        }
    }
    cout << dp[N][M] << '\n';
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#else
    freopen("hopscotch.in", "r", stdin);
    freopen("hopscotch.out", "w", stdout);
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