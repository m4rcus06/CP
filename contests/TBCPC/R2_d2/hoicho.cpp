#include <bits/stdc++.h>
#define siz(x) ((int)(x).size())
using i64 = long long;
using namespace std;

int n, m, k;
vector <pair <int, int>> info;

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    freopen("hoicho.inp", "r", stdin);
    freopen("hoicho.out", "w", stdout);

    //o <= x + s - 1 <= d
    //o - s + 1 <= x <= d - s + 1
    cin >> n >> m >> k;
    for (int i = 0; i < k; ++i) {
        int s, o, d;
        cin >> s >> o >> d;
        int L = max(1, o - s + 1);
        int R = min(m, d - s + 1);
        if (L > R) continue;
        info.push_back({L, 1});
        info.push_back({R + 1, -1});
    }
    sort(info.begin(), info.end());

    int ans = 0, s = 0;
    for (auto [x, y]: info) {
        s += y;
        ans = max(ans, s);
    }
    cout << ans << '\n';
    return 0;
}