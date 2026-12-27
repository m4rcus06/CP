/**
 * author:      marcus06
 * created:     27-04-2026 12:26:58
**/
#include <bits/stdc++.h>
using namespace std;
using lli = long long;

void solve() {
    int n; cin >> n;
    vector <int> p(n + 1);
    for (int i = 1; i <= n; ++i) cin >> p[i];

    vector <int> pos(n + 1);
    for (int i = 1; i <= n; ++i) pos[p[i]] = i;

    stack <int> st;
    vector <int> prv(n + 1);
    for (int i = n; i >= 1; --i) {
        while (!st.empty() && st.top() > pos[i]) st.pop();
        prv[pos[i]] = st.empty() ? 0 : st.top();
        st.push(pos[i]);
    }
    while(!st.empty()) st.pop();

    int res = 0;
    cout << res << '\n';
    vector <int> mark(n + 1);
    for (int i = 1; i <= n; ++i) {
        while (!st.empty() && st.top() > pos[i]) {
            res -= mark[st.top()];
            st.pop();
        }
        mark[pos[i]] = prv[pos[i]] != 0 && (st.empty() || prv[st.top()] != prv[pos[i]]);
        res += mark[pos[i]];
        st.push(pos[i]);
        cout << res << '\n';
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