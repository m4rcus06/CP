/**
 * author:      marcus06
 * created:     18-05-2026 20:38:46
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

template <typename T>
class fenwick_tree {
    int n;
    int msb;
    vector <T> t;
public:
    fenwick_tree() {}
    fenwick_tree(int _n): n(_n), msb(__lg(n)), t(n + 5) {}
    void update(int u, T delta) {
        for (; u <= n; u += u & -u) t[u] += delta;
    }
    T query(int u) {
        T res{};
        for (; u > 0; u -= u & -u) res += t[u];
        return res;
    }
    int find_kth(int sus) {
        int sum = 0, pos = 0;
        for (int i = msb; i >= 0; --i) {
            if (pos + (1 << i) <= n && sum + t[pos + (1 << i)] < sus) {
                sum += t[pos += (1 << i)];
            }
        }
        return pos + 1;
    }
};

const int N = int(5e5) + 5;

int t[N << 2];
void update(int x, int lhs, int rhs, int i, int p) {
    if (lhs > i || rhs < i) return;
    if (lhs == rhs) {
        t[x] = p;
        return;
    }
    int mid = (lhs + rhs) >> 1;
    if (i <= mid) update(2 * x, lhs, mid, i, p);
    else update(2 * x + 1, mid + 1, rhs, i, p);
    t[x] = min(t[2 * x], t[2 * x + 1]);
}

//return index in pos vector
int findLeft(int x, int lhs, int rhs, int i, int bound) {
    // cout << "ST: " << lhs << ' ' << rhs << ' ' << i << ' ' << bound << endl;
    if (lhs > i || t[x] >= bound) return -1;
    if (lhs == rhs) return lhs;
    int mid = (lhs + rhs) >> 1;
    int res = findLeft(2 * x + 1, mid + 1, rhs, i, bound);
    if (res == -1) res = findLeft(2 * x, lhs, mid, i, bound);
    return res;
}

//return index in pos vector
int findRight(int x, int lhs, int rhs, int i, int bound) {
    if (rhs < i || t[x] >= bound) return -1;
    if (lhs == rhs) return lhs;
    int mid = (lhs + rhs) >> 1;
    int res = findRight(2 * x, lhs, mid, i, bound);
    if (res == -1) res = findRight(2 * x + 1, mid + 1, rhs, i, bound);
    return res;
}

int f[N], p[N], pos[N];
void solve() {
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i) cin >> f[i];

    fenwick_tree <i64> ft(n);
    for (int i = 1; i <= n; ++i) ft.update(i, 1);
    for (int i = n; i >= 1; --i) {
        p[i] = ft.find_kth(f[i] + 1);
        ft.update(p[i], -1);
    }

    for (int i = 1; i <= n; ++i) pos[p[i]] = i;
    memset(t, 0x3f3f3f3f, sizeof t);
    for (int i = 1; i <= n; ++i) update(1, 1, n, i, pos[i]);

    for (int i = 1; i <= n; ++i) ft.update(i, p[i]);

    while (q--) {
        char type; cin >> type;
        if (type == '+') {
            int i; cin >> i;
            i = p[i];
            int j = findRight(1, 1, n, i, pos[i]);

            ft.update(pos[i], p[pos[j]] - p[pos[i]]);
            ft.update(pos[j], p[pos[i]] -p[pos[j]]);
            swap(p[pos[i]], p[pos[j]]);
            swap(pos[i], pos[j]);
            update(1, 1, n, i, pos[i]);
            update(1, 1, n, j, pos[j]);
            
            // for (int i = 1; i <= n; ++i) cout << p[i] << ' ';
            // cout << endl;
        } else if (type == '-') {
            int i; cin >> i;
            i = p[i];
            // cout << "DBG: " << i << ' ' << pos[i] << endl;
            // for (int i = 1; i <= n; ++i) cout << pos[i] << ' ';
            // cout << '\n';
            int j = findLeft(1, 1, n, i, pos[i]);
            //cout << "GOT: " << j << ' ' << pos[j] << endl;

            ft.update(pos[i], p[pos[j]] - p[pos[i]]);
            ft.update(pos[j], p[pos[i]] -p[pos[j]]);
            swap(p[pos[i]], p[pos[j]]);
            swap(pos[i], pos[j]);
            update(1, 1, n, i, pos[i]);
            update(1, 1, n, j, pos[j]);

            // for (int i = 1; i <= n; ++i) cout << p[i] << ' ';
            // cout << endl;
        } else {
            int l, r;
            cin >> l >> r;
            i64 ans = ft.query(r) - ft.query(l - 1);
            cout << ans << '\n';
        }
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