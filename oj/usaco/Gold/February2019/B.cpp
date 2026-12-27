/**
 * author:      marcus06
 * created:     22-04-2026 20:37:01
**/
#include <bits/stdc++.h>
using namespace std;
using lli = long long;

void solve() {
    int n; cin >> n;
    vector <int> dish(n);
    for (int i = 0; i < n; ++i) cin >> dish[i];

    auto possible = [&](int sz) -> bool {
        vector <vector <int>> stk;
        int first = 0;
        auto find_id = [&](int o) -> int {
            int l = first - 1, r = stk.size();
            while (r - l > 1) {
                int mid = (l + r) >> 1;
                if (stk[mid].back() >= o)
                    r = mid;
                else
                    l = mid;
            }
            return r;
        };

        vector <int> ord;
        for (int i = 0; i < sz; ++i) ord.push_back(dish[i]);
        sort(ord.begin(), ord.end());

        int ptr = 0;
        for (int i = 0; i < sz; ++i) {
            while (first < (int) stk.size() && stk[first].empty()) first++;
            int id = find_id(dish[i]);
            if (id == (int) stk.size()) stk.push_back({dish[i]});
            else stk[id].push_back(dish[i]);
            
            while (first < (int) stk.size() && stk[first].back() == ord[ptr]) {
                ptr++;
                stk[first].pop_back();
                if (stk[first].empty()) first++;
            }
        }
        return ptr == (int) ord.size();
    };

    int l = 1, r = n + 1;
    while (r - l > 1) {
        int mid = (l + r) >> 1;
        if (possible(mid))
            l = mid;
        else
            r = mid;
    }

    cout << l << '\n';
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#else
    freopen("dishes.in", "r", stdin);
    freopen("dishes.out", "w", stdout);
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