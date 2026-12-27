#include <bits/stdc++.h>
using namespace std;

const long long INF = 1E18;

struct Computer {
    int core, factor, value;

    Computer (int _core = 0, int _factor = 0, int _value = 0):
        core(_core), factor(_factor), value(_value) {}
    
    bool operator < (const Computer &other) {
        if (factor == other.factor) return value < other.value;
        return factor > other.factor;
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);


    int n;
    cin >> n;
    vector <Computer> computers(n);
    for (int i = 0; i < n; ++i) {
        int c, f, v;
        cin >> c >> f >> v;
        v *= -1;
        computers[i] = Computer(c, f, v);
    }

    int m;
    cin >> m;
    vector <Computer> orders(m);
    for (int i = 0; i < m; ++i) {
        int c, f, v;
        cin >> c >> f >> v;
        c *= -1;
        orders[i] = Computer(c, f, v);
    }

    vector <Computer> all;
    for (auto c: computers) all.push_back(c);
    for (auto c: orders) all.push_back(c);
    sort(all.begin(), all.end());

    int max_cores = 50 * 2200;
    vector <long long> dp(max_cores + 5, -INF);
    dp[0] = 0;
    for (int i = 0; i < (int) all.size(); ++i) {
        Computer cur = all[i];
        // cout << cur.core << " " << cur.factor << " " << cur.value << endl;

        vector <long long> ndp(max_cores + 5, -INF);
        for (int j = 0; j <= max_cores; ++j) {
            ndp[j] = max(ndp[j], dp[j]);
            if (j + cur.core >= 0 && j + cur.core <= max_cores) {
                ndp[j + cur.core] = max(ndp[j + cur.core], dp[j] + cur.value);
            }
        }
        swap(dp, ndp);
    }

    cout << *max_element(dp.begin(), dp.end()) << '\n';
    return 0;
}