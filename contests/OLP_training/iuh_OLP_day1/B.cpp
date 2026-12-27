#include <bits/stdc++.h>
using namespace std;

struct FenwickTree {
    int n;
    vector <int> t;

    FenwickTree(int _n): n(_n) {
        t.resize(n + 5);
    }

    void update(int u, int delta) {
        for (; u <= n; u += u & -u) t[u] += delta;
    }

    int query(int u) {
        int res = 0;
        for (; u > 0; u -= u & -u) res += t[u];
        return res;
    }
};

template <typename T>
void compress(vector <T> &v) {
    vector <T> vals = v;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    for (auto &x: v) {
        x = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n, k;
    cin >> n >> k;
    
    vector <int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector <int> pre(n + 1);
    for (int i = 0; i < n; ++i) {
        pre[i + 1] = pre[i] + (a[i] >= k ? 1 : -1);
    }

    compress(pre);

    FenwickTree fenw(n + 1);
    int x = pre[0] + 1;
    fenw.update(x, 1);

    long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        int x = pre[i] + 1;
        ans += fenw.query(x);
        fenw.update(x, 1);
    }

    cout << ans << '\n';
    return 0;
}