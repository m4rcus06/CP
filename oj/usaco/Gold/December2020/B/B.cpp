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
const string PATTERN = "AGCT";
map <char, int> ID = {{'A', 0}, {'G', 1}, {'C', 2}, {'T', 3}};

void add(int &x, int y) {
    x += y;
    if (x >= MOD) x -= MOD;
}

void subtask_12(string S) {
    int N = S.size();
    S = "$" + S;

    //ways[l][r][s_l][s_r] : number of ways to fill l, r such that it start with s_l and end with s_r
    vector ways(N + 1, vector (N + 1, vector (4, vector <int> (4))));
    for (int l = 1; l <= N; ++l) {
        for (int sl = 0; sl < 4; ++sl) {
            if (S[l] != '?' && S[l] != PATTERN[sl]) continue;
            ways[l][l][sl][sl] = 1;

            for (int r = l + 1; r <= N; ++r) {
                for (int sr = 0; sr < 4; ++sr) {
                    if (S[r] != '?' && S[r] != PATTERN[sr]) continue;

                    for (int prv = 0; prv < 4; ++prv) {
                        if (sr != prv) add(ways[l][r][sl][sr], ways[l][r - 1][sl][prv]);
                    }
                }
            }
        }
    }

    vector dp(N + 1, vector <int> (4));
    for (int i = 1; i <= N; ++i) {
        for (int k = 0; k < 4; ++k) {
            if (S[i] != '?' && S[i] != PATTERN[k]) continue;

            for (int st = 0; st < 4; ++st) {
                if (S[1] == '?' || S[1] == PATTERN[st]) {
                    add(dp[i][st], ways[1][i][st][k]);
                }

                for (int j = i - 1; j > 0; --j) {
                    if (S[j + 1] != '?' && S[j + 1] != PATTERN[st]) continue;
                    add(dp[i][st], (i64) ways[j + 1][i][st][k] * dp[j][k] % MOD);
                }
            }
        }
    }

    int ans = 0;
    for (int k = 0; k < 4; ++k) ans = (ans + dp[N][k]) % MOD;
    cout << ans << '\n';
}

void subtask_3(string S) {
    int N = S.size();
    S = "$" + S;

    /*
        dp[i][last_start][cur_start][cur_end] = number of feasible strings such that:
        + second last block start with 'last_start'
        + last block start with 'cur_start' and end with 'cur_end'
    */
    vector dp(N + 1, vector (4, vector (4, vector <int> (4))));
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (S[1] == '?' || S[1] == PATTERN[j]) dp[1][i][j][j] = 1;
        }
    }

    for (int i = 2; i <= N; ++i) {
        for (int cur_end = 0; cur_end < 4; ++cur_end) {
            if (S[i] != '?' && S[i] != PATTERN[cur_end]) continue;

            for (int cur_start = 0; cur_start < 4; ++cur_start) {
                for (int last_end = 0; last_end < 4; ++last_end) {
                    for (int last_start = 0; last_start < 4; ++last_start) {
                        if (last_end != cur_end) {
                            //extend this block, there can't be two equal letters that are adjacent inside one block
                            add(dp[i][last_start][cur_start][cur_end], dp[i - 1][last_start][cur_start][last_end]);
                        }
                        if (last_start == last_end) {
                            //make new block, make sure the last letter of the last block equal first character of second-to-last block
                            add(dp[i][cur_start][cur_end][cur_end], dp[i - 1][last_start][cur_start][last_end]);
                        }
                    }
                }
            }
        }
    }

    int ans = 0;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            add(ans, dp[N][i][j][i]);
        }
    }
    cout << ans << '\n';
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string S;
    cin >> S;

    if (siz(S) <= 100) subtask_12(S);
    else subtask_3(S);
    return 0;
}
