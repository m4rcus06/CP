/**
 * author:      marcus06
 * created:     27-04-2026 23:16:10
**/
#include <bits/stdc++.h>
using namespace std;
using lli = long long;

//view the process as inserting element into a BST
//for each x, if Bessie say "LO", we go to the right child
//            if Bessie say "HI", we go to the left child
//then we calculate the contribution of each node to the answer

void solve() {
    int n; cin >> n;
    set <pair <int, int>> s;
    vector <int> d(n + 1);
    for (int i = 0; i < n; ++i) {
        int x; cin >> x;
        auto u = s.upper_bound({x, 0});
        if (u != s.end()) {
            if (u != s.begin()) {
                auto l = prev(u);
                if (l->second < u->second) {
                    ++d[x];
                    --d[u->first];
                }
            } else {
                ++d[x];
                --d[u->first];
            }
        }
        s.insert({x, i});
    }

    int ans = 0;
    for (int i = 0; i <= n; ++i) {
        ans += d[i];
        cout << ans << '\n';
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