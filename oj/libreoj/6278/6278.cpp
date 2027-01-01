/**
 * author:      marcus06
 * created:     27-12-2026 14:02:28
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

struct Block {
    vector <i64> a, sorted;
    i64 lazy = 0;

    void add_back(int x) {
        a.push_back(x);
    }

    void rebuild() {
        sorted = a;
        sort(sorted.begin(), sorted.end());
    }

    void addAll(int x) {
        lazy += x;
    }

    void addPartial(int l, int r, int x) {
        for (int i = l; i <= r; ++i) a[i] += x;
        rebuild();
    }

    int countAll(i64 x) {
        return lower_bound(sorted.begin(), sorted.end(), x - lazy) - sorted.begin();
    }

    int countPartial(int l, int r, i64 x) {
        int res = 0;
        for (int i = l; i <= r; i++) res += (a[i] + lazy < x);
        return res;
    }

    int size() const {
        return siz(a);
    }
};

void solve() {
    int n;
    cin >> n;

    const int B = 250;

    vector <Block> blocks(n / B + 1);
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        blocks[i / B].add_back(x);
    }
    for (int i = 0; i <= n / B; ++i) {
        blocks[i].rebuild();
    }

    for (int q = 0; q < n; ++q) {
        int opt, l, r, c;
        cin >> opt >> l >> r >> c;
        --l;
        --r;

        if (opt == 0) {
            if (l / B == r / B) {
                blocks[l / B].addPartial(l % B, r % B, c);
            } else {
                for (int i = l / B + 1; i < r / B; ++i) blocks[i].addAll(c);
                blocks[l / B].addPartial(l % B, blocks[l / B].size() - 1, c);
                blocks[r / B].addPartial(0, r % B, c);
            }
        } else {
            i64 limit = (i64) c * c;
            int ans = 0;
            if (l / B == r / B) {
                ans += blocks[l / B].countPartial(l % B, r % B, limit);
            } else {
                for (int i = l / B + 1; i < r / B; ++i) ans += blocks[i].countAll(limit);
                ans += blocks[l / B].countPartial(l % B, blocks[l / B].size() - 1, limit);
                ans += blocks[r / B].countPartial(0, r % B, limit);
            }
            cout << ans << '\n';
        }
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tt = 1;
    while (tt--) {
        solve();
    }

    return 0;
}