/**
 * author:      marcus06
 * created:     24-05-2026 10:59:54
**/
#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

using i64 = long long;

const string s[] = {"Spades", "Clubs", "Diamonds", "Hearts"};

void solve() {
    vector <int> info(4);
    cin >> info[0] >> info[1] >> info[2] >> info[3];

    int cnt = 0;
    for (int i = 0; i < 4; ++i) cnt += (info[i] > 13);

    if (cnt > 1) {
        cout << "Invalid" << '\n';
    } else if (cnt == 0) {
        cout << "Impossible" << '\n';
    } else {
        int pos = max_element(info.begin(), info.end()) - info.begin();
        cout << s[pos] << '\n';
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