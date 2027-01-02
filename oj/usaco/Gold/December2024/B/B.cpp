#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

#ifdef LOCAL
#include "debug.h"
#else
#define debug(...)
#endif

using i64 = long long;
using u64 = unsigned long long;

const int MOD = int(1e9) + 7;

void subtask_12(int N, string S) {
    vector <array <int, 2>> cnt(N + 1);
    for (int i = 1; i <= N; ++i) {
        cnt[i] = cnt[i - 1];
        if (S[i] == 'R') cnt[i][0] += 1;
        else if (S[i] == 'B') cnt[i][1] += 1;
    }

    auto feasible = [&](int l, int r) {
        if ((r - l + 1) % 2 != 0) return false;
        int mid = (l + r) / 2;
        return (cnt[mid][1] - cnt[l - 1][1] == 0 && cnt[r][0] - cnt[mid][0] == 0);
    };

    vector <int> dp(N + 1);
    dp[0] = 1;
    for (int i = 1; i <= N; ++i) {
        if (S[i] == 'X') dp[i] = dp[i - 1];
        for (int j = i - 1; j > 0; j -= 2) {
            if (feasible(j, i)) {
                dp[i] = (dp[i] + dp[j - 1]) % MOD;
            }
        }
    }
    cout << dp[N] << '\n';
}

void subtask_3(int N, string S) {
    int last_red = 0;
    vector <int> blue;

    vector <array <int, 2>> pre(N + 1);
    auto range_sum = [&](int l, int r, int p) {
        if (l > r) return 0;
        return (pre[r][p] - (l > 0 ? pre[l - 1][p] : 0) + MOD) % MOD;
    };

    vector <int> dp(N + 1);
    dp[0] = 1;
    pre[0][0] = 1;
    for (int i = 1; i <= N; ++i) {
        if (S[i] == 'X') dp[i] = dp[i - 1];
        else if (S[i] == 'R') last_red = i;
        else blue.push_back(i);

        int lower = i - 2 * (i - last_red + 1);
        dp[i] = (dp[i] + range_sum(lower + 1, i - 1, i & 1)) % MOD;

        int upper = i - 1;
        for (int j = siz(blue) - 1; j >= 0; --j) {
            int L = max(lower + 1, 2 * blue[j] - i);
            int R = blue[j] - 1;
            if (R <= lower) break;

            dp[i] = (dp[i] - range_sum(L, min(upper - 1, R), i & 1) + MOD) % MOD;
            upper = L - 1;
        }

        pre[i] = pre[i - 1];
        pre[i][i & 1] = (pre[i][i & 1] + dp[i]) % MOD;
    }
    cout << dp[N] << '\n';
}

struct FenwickTree {
    int n;
    vector <int> f;
    FenwickTree() {}
    FenwickTree(int _n): n(_n) {
        f.resize(n + 1);
    }

    void update(int u, int x) {
        for (; u <= n; u += u & -u) f[u] = (f[u] + x) % MOD;
    }

    int sum(int u) {
        int res = 0;
        for (; u > 0; u -= u & -u) res = (res + f[u]) % MOD;
        return res;
    }
    int range_sum(int l, int r) {
        if (l > r) return 0;
        int res = sum(r);
        if (l > 0) res = (res - sum(l - 1) + MOD) % MOD;
        return res;
    }
};

void subtask_4(int N, string S) {
    int last_red = 0;
    vector <int> nxt_blue(N + 1, N + 1);
    for (int i = N; i >= 1; --i) {
        if (i < N) nxt_blue[i] = nxt_blue[i + 1];
        if (S[i] == 'B') nxt_blue[i] = i;
    }

    vector <FenwickTree> fenw(2);
    fenw[0] = FenwickTree(N + 1);
    fenw[1] = FenwickTree(N + 1);

    vector <int> dp(N + 1);
    vector <vector <int>> events(N + 2);
    dp[0] = 1;
    fenw[0].update(1, 1);
    if (2 * nxt_blue[1] <= N) events[2 * nxt_blue[1]].push_back(0);

    for (int i = 1; i <= N; ++i) {
        if (S[i] == 'X') dp[i] = dp[i - 1];
        else if (S[i] == 'R') last_red = i;

        if (i < N) {
            int b = nxt_blue[i + 1];
            if (2 * b - i <= N) events[2 * b - i].push_back(i);
        }
        for (int x: events[i]) fenw[x & 1].update(x + 1, MOD - dp[x]);

        int lower = i - 2 * (i - last_red + 1);
        dp[i] = (dp[i] + fenw[i & 1].range_sum(lower + 2, i)) % MOD;
        fenw[i & 1].update(i + 1, dp[i]);
    }
    cout << dp[N] << '\n';
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N;
    cin >> N;

    string S;
    cin >> S;
    S = "$" + S;

    int cr = count(S.begin(), S.end(), 'R');
    int cb = count(S.begin(), S.end(), 'B');

    if (N <= 10000) subtask_12(N, S);
    else if (cr + cb <= 100) subtask_3(N, S);
    else subtask_4(N, S);
    return 0;
}
