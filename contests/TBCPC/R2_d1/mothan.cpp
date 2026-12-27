#include <bits/stdc++.h>
using i64 = long long;
using namespace std;

const int N = int(2006);
const int mod = int(1e6) + 3;

int n, m, a[2 * N];

int subtask_1() {
    int ans = 0;
    stack <int> stk;
    for (int mask = 0; mask < (1 << (2 * n)); ++mask) {
        while (!stk.empty()) stk.pop();
        bool ok = true;
        for (int i = 0; i < 2 * n; ++i) {
            if ((mask >> i) & 1) {
                if (stk.empty() || a[i + 1] - a[stk.top()] > m) {
                    ok = false;
                    break;
                }
                stk.pop();
            } else {
                stk.push(i + 1);
            }
        }
        if (!stk.empty()) ok = false;
        ans += ok;
    }
    ans %= mod;
    return ans;
}

void add(int &a, int b) {
    a += b;
    if (a >= mod) a -= mod;
}
void sub(int &a, int b) {
    a -= b;
    if (a < 0) a += mod;
}

int subtask_2() {
    vector <vector <int>> dp(2 * n + 1, vector <int> (2 * n + 1, 0));
    dp[0][0] = 1;
    for (int i = 1; i <= 2 * n; ++i) {
        for (int j = 0; j <= n; ++j) {
            if (j > 0) add(dp[i][j], dp[i - 1][j - 1]);
            if (j + 1 <= 2 * n) add(dp[i][j], dp[i - 1][j + 1]);
        }
    }
    return dp[2 * n][0];
}

int catalan[2 * N];
void init() {
    catalan[0] = catalan[1] = 1;
    for (int i = 2; i <= n; ++i) {
        catalan[i] = 0;
        for (int j = 0; j < i; ++j) {
            catalan[i] += (i64) catalan[j] * catalan[i - j - 1] % mod;
            if (catalan[i] >= mod) {
                catalan[i] -= mod;
            }
        }
    }
}

int opt() {
    init();
    vector <int> dp(2 * n + 1);
    dp[0] = 1;
    for (int i = 1; i <= 2 * n; ++i) {
        for (int j = 1; j <= i; ++j) {
            if (a[i] - a[j] <= m) {
                int len = i - j + 1;
                if (len % 2 != 0) continue;

                int x = (i64) dp[j - 1] * catalan[len / 2] % mod;
                add(dp[i], x);
                break;
            }
        }
    }
    return dp[2 * n];
}

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    freopen("mothan.inp", "r", stdin);
    freopen("mothan.out", "w", stdout);

    cin >> n >> m;
    for (int i = 1; i <= 2 * n; ++i) cin >> a[i];

    if (n <= 10) {
        cout << subtask_1() << '\n';
        return 0;
    }

    if (a[2 * n] - a[1] <= m) {
        cout << subtask_2() << endl;
        return 0;
    }

    cout << opt() << '\n';
    return 0;
}