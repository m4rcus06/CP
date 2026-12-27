/**
 * author:      marcus06
 * created:     25-12-2026 14:06:37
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

void solve() {
    int n;
    cin >> n;

    vector <int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    deque <int> dq;
    queue <int> q;
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        q.push(i);
        while (!dq.empty() && a[dq.back()] > a[i]) dq.pop_back();
        dq.push_back(i);

        if (siz(q) >= a[dq.front()]) {
            int x = a[dq.front()];
            int nxt = max(dq.front() + 1, q.front() + x);
            while (!q.empty() && q.front() < nxt) q.pop();
            while (!dq.empty() && dq.front() < nxt) dq.pop_front();
            ans++;
        }
    }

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