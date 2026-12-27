/**
 * author:      marcus06
 * created:     17-05-2026 18:53:25
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

void solve() {
    int n; cin >> n;

    auto ask = [&](int l, int r) -> int {
        if (l > r) swap(l, r);
        cout << "? " << l << ' ' << r << endl;
        int res; cin >> res;
        return res;
    };

    stack <array <int, 3>> nodes;
    vector <pair <int, int>> childs(2 * n);
    int cur = n + 1;
    int cnt = 0;
    for (int i = 1; i <= n; ++i) {
        array <int, 3> curNode = {i, i, i};
        while (siz(nodes) > 0) {
            auto lst = nodes.top();
            cnt++;
            if (ask(lst[1], i) == 1) {
                childs[cur] = {lst[0], curNode[0]};
                curNode = {cur, lst[1], i};
                cur++;
                nodes.pop();
            } else {
                break;
            }
        }
        nodes.push(curNode);
    }

#ifdef LOCAL
    cout << "WHO ASKED: " << cnt << endl;
#endif
    cout << "! ";
    for (int i = n + 1; i < 2 * n; ++i) cout << childs[i].first << ' ' << childs[i].second << ' ';
    cout << endl;
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#endif

    int tt = 1;
    cin >> tt;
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
