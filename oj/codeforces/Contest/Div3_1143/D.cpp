/**
 * author:      marcus06
 * created:     25-12-2026 13:28:43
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

i64 step(i64 cur) {
    i64 add = 1;
    while (cur % 2 == 0) {
        add *= 2;
        cur /= 2;
    }
    return add;
}

void solve() {
    int n;
    cin >> n;

    vector <int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    sort(a.begin(), a.end());

    vector <pair <i64, i64>> seq;
    for (int i = 0; i < n; ++i) {
        if (seq.empty() || a[i] != seq.back().first) seq.emplace_back(a[i], 1);
        else seq.back().second++;
    }

    set <pair <i64, i64>> all(seq.begin(), seq.end());
    i64 ans = 0;
    while (siz(all) > 1) {
        auto beg = all.begin();
        ans += beg->second - 1;

        if (beg->second > 1) {
            i64 nxt = beg->first + step(beg->first);
            auto it = all.lower_bound(make_pair(nxt, 0));
            if (it == all.end() || it->first != nxt) {
                all.insert({nxt, beg->second - 1});
            } else {
                auto new_pair = make_pair(nxt, it->second + beg->second - 1);
                all.erase(it);
                all.insert(new_pair);
            }
        }
        all.erase(beg);
    }
    ans += (all.begin()->second) * (all.begin()->second - 1) / 2;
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