#include <bits/stdc++.h>
using i64 = long long;
using namespace std;

int n, k;
vector <int> a;

i64 sum(int l, int r) {
    if (l > r) return 0;
    return (i64) (l + r) * (r - l + 1) / 2;
}

namespace subtask_1 {
    bool check() {
        int mn = *min_element(1 + a.begin(), a.end());
        int mx = *max_element(1 + a.begin(), a.end());
        return mn == mx;
    }

    void solve() {
        i64 ans = (i64) a[1] * k;
        for (int i = 1; i <= n; ++i) {
            int d = min(i - 1, n - i);
            d = min(d, k / 2);
            i64 add = d * (d + 1) + sum(d + 1, k - d); //d + 1 + (k - 2d) - 1
            cout << ans + add << '\n';
        }
        cout << '\n';
    }
}; //subtask 1

namespace subtask_2 {
    bool check() {
        return k == n;
    }

    void solve() {
        i64 s = accumulate(a.begin() + 1, a.end(), 0LL);
        for (int i = 1; i <= n; ++i) {
            cout << s + sum(1, i - 1) + sum(1, n - i) << ' ';
        }
        cout << '\n';
    }
}; //subtask 2

namespace subtask_3 {
    bool check() {
        return n <= 1000;
    }  

    void solve() {
        for (int i = 1; i <= n; ++i) {
            i64 ans = 0;
            priority_queue <int> pq;
            for (int j = 1; j <= n; ++j) pq.push(a[j] + abs(i - j));
            while ((int) pq.size() > k) pq.pop();
            while (!pq.empty()) {
                ans += pq.top();
                pq.pop();
            }
            cout << ans << ' ';
        }
        cout << '\n';
    }
};

namespace subtask_4 {
    bool check() {
        return k == 1;
    }

    const int N = int(1e5) + 5;
    const int INF = int(1e9) + 7;

    int t[N << 2];
    void update(int x, int lhs, int rhs, int i, int value) {
        if (lhs > i || rhs < i) return;
        if (lhs == rhs) {
            t[x] = value;
            return;
        }
        int mid = (lhs + rhs) >> 1;
        if (i <= mid) update(2 * x, lhs, mid, i, value);
        else update(2 * x + 1, mid + 1, rhs, i, value);
    }
    int query(int x, int lhs, int rhs, int l, int r) {
        if (lhs > r || rhs < l) return INF;
        if (lhs >= l && rhs <= r) return t[x];
        int mid = (lhs + rhs) >> 1;
        return min(query(2 * x, lhs, mid, l, r), query(2 * x + 1, mid + 1, rhs, l, r));
    }
    
    void solve() {
        for (int i = 1; i < (N << 2); ++i) t[i] = INF;
        for (int i = 1; i <= n; ++i) {
            update(1, 1, n, i, a[i] + i);
        }
        for (int i = 1; i <= n; ++i) {
            update(1, 1, n, i, a[i] - i);
            i64 ans = query(1, 1, n, 1, i) + i;
            if (i + 1 <= n) ans = min(ans, (i64) query(1, 1, n, i + 1, n) - i);
            cout << ans << ' ';
        }
        cout << '\n';
    }
}; //subtask 4

template <typename T>
class fenwick_tree {
    int n;
    int LOG;
    vector <T> t;
public:
    fenwick_tree(int _n): n(_n), LOG(__lg(n)), t(n + 5) {}
    void update(int u, T x) {
        for (; u <= n; u += u & -u) t[u] += x;
    }
    T query(int u) {
        T res{};
        for (; u > 0; u -= u & -u) res += t[u];
        return res;
    }
    int kth(int K) {
        int pos = 0, sum = 0;
        for (int i = LOG; i >= 0; --i) {
            if (pos + (1 << i) <= n && sum + t[pos] + (1 << i) < K) {
                sum += t[pos += (1 << i)];
            }
        }
        return pos + 1;
    }
};

void solve() {
    if (subtask_1::check()) return subtask_1::solve();
    if (subtask_2::check()) return subtask_2::solve();
    if (subtask_3::check()) return subtask_3::solve();
    if (subtask_4::check()) return subtask_4::solve();

    int mx = *max_element(1 + a.begin(), a.end());

    int offset = n + 1;
    int sz = mx + n + offset;
    fenwick_tree <int> cntL(2 * sz), cntR(2 * sz);
    fenwick_tree <i64> sumL(2 * sz), sumR(2 * sz);
    for (int i = 1; i <= n; ++i) {
        cntR.update(a[i] + i + offset, 1);
        sumR.update(a[i] + i + offset, a[i] + i);
    }

    //a[j] - j + i <= x
    //a[j] + j - i <= x
    auto getKth = [&](int i) -> int {
        int l = -1, r = mx + n;
        while (r - l > 1) {
            int mid = (l + r) >> 1;
            int LB = mid - i + offset;
            int RB = mid + i + offset;
            if (cntL.query(LB) + cntR.query(RB) >= k) r = mid;
            else l = mid;
        }
        return r;
    };

    for (int i = 1; i <= n; ++i) {
        cntL.update(a[i] - i + offset, 1);
        sumL.update(a[i] - i + offset, a[i] - i);
        cntR.update(a[i] + i + offset, -1);
        sumR.update(a[i] + i + offset, -(a[i] + i));
        int kth = getKth(i);

        int LB = kth - i + offset;
        int RB = kth + i + offset;
        i64 ans = sumL.query(LB) + sumR.query(RB);
        ans += (i64) cntL.query(LB) * i - (i64) cntR.query(RB) * i;
        ans -= (cntL.query(LB) + cntR.query(RB) - k) * kth;
        cout << ans << ' ';
    }
    cout << '\n';
}

int main() {
    freopen("bartender.inp", "r", stdin);
    freopen("bartender.out", "w", stdout);
    cin >> n >> k;
    a.resize(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    solve();
    return 0;
}
