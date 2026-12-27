#include <bits/stdc++.h>
using namespace std;

bool isPrime(int x) {
    for (int i = 2; i * i <= x; ++i) {
        if (x % i == 0) return false;
    }
    return x > 1;
}

long long toInt(string s) {
    long long res = 0;
    for (auto c: s) res = res * 10 + (c - '0');
    return res;
}

string to_str(int x) {
    string res;
    while (x > 0) {
        res.push_back((x % 10) + '0');
        x /= 10;
    }
    reverse(res.begin(), res.end());
    return res;
}

int digit_sum(string s) {
    int res = 0;
    for (auto c: s) res += c - '0';
    return res;
}

vector <long long> total = {2, 3, 5, 7};
void gen(int bound) {
    for (int i = 1; i <= bound; ++i) {
        string s = to_str(i);
        string t = s;
        reverse(t.begin(), t.end());

        int dsum = digit_sum(s) * 2;
        for (int d = 0; d <= 9; ++d) {
            if (isPrime(dsum + d)) {
                total.push_back(toInt(s + to_string(d) + t));
            }
        }
        if (isPrime(dsum)) total.push_back(toInt(s + t));
    }
    sort(total.begin(), total.end());
    total.erase(unique(total.begin(), total.end()), total.end());
}

long long brute(long long L, long long R) {
    auto isPalin = [&](string s) -> bool {
        int l = 0, r = (int) s.size() - 1;
        while (l < r) {
            if (s[l] != s[r]) return false;
            l++;
            r--;
        }
        return true;
    };

    long long ans = 0;
    for (int i = L; i <= R; ++i) {
        string s = to_str(i);
        if (isPalin(s) && isPrime(digit_sum(s))) {
            ans++;
            cout << i << "\n";
        }
    }
    return ans;
}

long long opt(long long L, long long R) {
    return upper_bound(total.begin(), total.end(), R) - lower_bound(total.begin(), total.end(), L);
}

mt19937 rng(30052006);
void test() {
    int L = rng() % (int(1e6));
    int R = rng() % (int(1e6));
    if (L > R) swap(L, R);

    if (brute(L, R) != opt(L, R)) {
        cout << L << " " << R << endl;
        cout << brute(L, R) << " " << opt(L, R) << endl;
        exit(0);
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    gen(1e6);
    long long L, R;
    cin >> L >> R;
    cout << opt(L, R) << '\n';
    return 0;
}
