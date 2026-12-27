/**
 * author:      marcus06
 * created:     24-05-2026 12:10:32
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;
using u64 = unsigned long long;

bool good(u64 x) {
    if (x % 6 == 0 || x % 7 == 0) return false;
    while (x > 0) {
        if (x % 10 == 6 || x % 10 == 7) return false;
        x /= 10;
    }
    return true;
}

void gay() {
    freopen("out", "w", stdout);
    for (int i = 1; i <= 100000; ++i) {
        if (good(i)) cout << i << '\n';
    }
}

string nxt(string s) {
    for (int i = 0; i < siz(s); ++i) {
        if (s[i] == '6' || s[i] == '7') {
            if (s[i] == '6') ++s[i];
            if (s[i] == '7') ++s[i];
            for (int j = i + 1; j < siz(s); ++j) s[j] = '0';
            break;
        }
    }
    return s;
}

u64 toInt(string s) {
    u64 res = 0;
    for (auto x: s) res = res * 10 + (x - '0');
    return res;
}

void solve() {
    string s; cin >> s;
    s = nxt(s);

    u64 cur = 0;
    for (int i = 0; i < siz(s); ++i) cur = cur * 10 + (s[i] - '0');
    while (!good(cur)) {
        string dih = to_string(cur);
        dih = nxt(dih);
        u64 nxt = toInt(dih);
        if (nxt == cur) ++nxt;
        cur = nxt;
    }
    cout << cur << '\n';
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    auto begin = std::chrono::high_resolution_clock::now();
#endif

    // gay();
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