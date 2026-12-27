/**
 * author:      marcus06
 * created:     09-09-2026 23:07:27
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

template <typename T>
using min_heap = priority_queue <T, vector <T>, greater <T>>;

void solve() {
    int n, m;
    cin >> n >> m;

    vector <int> px(n), py(n);
    for (int i = 0; i < n; ++i) {
        cin >> px[i] >> py[i];
        py[i] += 1;
    }

    vector <int> sx(m), sy(m);
    for (int i = 0; i < m; ++i) {
        cin >> sx[i] >> sy[i];
        sy[i] += 1;
    }

    vector <vector <int>> at(n + 2);
    for (int i = 0; i < n; ++i) {
        at[py[i]].push_back(px[i]);
    }

    min_heap <int> pq;
    //sum, minimum element, count
    vector <array <i64, 3>> info(n + 2);
    i64 sum = 0;
    for (int k = n + 1; k >= 1; --k) {
        for (int x: at[k]) {
            pq.push(x);
            sum += x;
        }
        while (siz(pq) > k) {
            sum -= pq.top();
            pq.pop();
        }

        if (!pq.empty()) info[k] = {sum, pq.top(), siz(pq)};
    }

    i64 best = 0;
    vector <i64> exclude(n + 2);
    for (int k = 1; k <= n + 1; ++k) {
        best = max(best, info[k][0]);
        exclude[k] = info[k][0];
        if (info[k][2] == k) exclude[k] -= info[k][1];

        exclude[k] = max(exclude[k], exclude[k - 1]);
    }

    for (int i = 0; i < m; ++i) {
        int x = sx[i], y = sy[i];
        cout << max(best, exclude[y] + x) << ' ';
    }
    cout << '\n';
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