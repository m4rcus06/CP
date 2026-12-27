/**
 * author:      marcus06
 * created:     06-05-2026 13:31:52
**/
#include <bits/stdc++.h>
using namespace std;
using lli = long long;

bool ok(string s) {
    int x = 0;
    for (auto c: s) {
        x += (c == '(' ? 1 : -1);
        if (x < 0) return false;
    }
    return x == 0;
}

void solve() {
    int n; cin >> n;
    string A, B; cin >> A >> B;

    vector <int> sa(n + 1), sb(n + 1);
    for (int i = 0; i < n; ++i) {
        sa[i + 1] = sa[i] + (A[i] == '(' ? 1 : -1);
        sb[i + 1] = sb[i] + (B[i] == '(' ? 1 : -1);
    }

    if (sa[n] < sb[n]) {
        swap(A, B);
        swap(sa, sb);
    }

    if (sa[n] + sb[n] != 0 || sa[n] % 2 != 0) {
        cout << "NO" << endl;
        return;
    }

    int cntA = 0, cntB = 0;
    int sx = 0, sy = 0;
    for (int i = 0; i < n; ++i) {
        sx += (A[i] == '(' ? 1 : -1);
        sy += (B[i] == '(' ? 1 : -1);
        if (sx < 2) {
            cntA = 0;
        } else {
            if (A[i] == '(' && B[i] == ')') cntA++;
        }
        if (sy < 2) {
            cntB = 0;
        } else {
            if (B[i] == '(' && A[i] == ')') cntB++;
        }

        if (sy < 0) {
            if (cntA == 0) {
                cout << "NO" << '\n';
                return;
            }
            cntA--;
            sx -= 2;
            sy += 2;
        }
        if (sx < 0) {
            if (cntB == 0) {
                cout << "NO" << '\n';
                return;
            }
            cntB--;
            sx += 2;
            sy -= 2;
        }
    }
    cout << "YES" << '\n';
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