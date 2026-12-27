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
        return upper_bound(sorted.begin(), sorted.end(), x - lazy) - lower_bound(sorted.begin(), sorted.end(), x - lazy);
    }

    int countPartial(int l, int r, i64 x) {
        int res = 0;
        for (int i = l; i <= r; i++) res += (a[i] + lazy <= x);
        return res;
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
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tt = 1;
    while (tt--) {
        solve();
    }

    return 0;
}