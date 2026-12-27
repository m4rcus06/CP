/**
 * author:      marcus06
 * created:     31-05-2026 15:52:37
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;
using Data = array <int, 5>;

template <typename T>
class fenwick_tree {
    int n;
    vector <T> tree;
public:
    fenwick_tree(int _n): n(_n), tree(n) {}
    void update(int u, T x) {
        for (; u <= n; u += u & -u) tree[u] += x;
    }
    T query(int u) {
        T res{};
        for (; u > 0; u -= u & -u) res += tree[u];
        return res;
    }
};

void solve() {
    int n, q;
    cin >> n >> q;
    vector <pair <int, int>> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(a.begin(), a.end());

    //{L, R, bound, type : {+1, -1}, ID}
    vector <Data> queries;
    for (int i = 0; i < q; ++i) {
        int l, r, x, y;
        cin >> l >> r >> x >> y;
        queries.push_back({l, r, y, 1, i});
        queries.push_back({l, r, x - 1, -1, i});
    }
    sort(queries.begin(), queries.end(), [&](const Data& x, const Data& y) {
        return x[2] < y[2];
    });

    fenwick_tree <int> fenw(n + 1);
    vector <int> ans(q);
    int ptr = 1;
    for (auto [L, R, bound, sgn, idx]: queries) {
        while (ptr <= n && a[ptr].first <= bound) {
            fenw.update(a[ptr].second, 1);
            ptr++;
        }
        ans[idx] += sgn * (fenw.query(R) - fenw.query(L - 1));
    }

    for (int i = 0; i < q; ++i) cout << ans[i] << '\n';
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