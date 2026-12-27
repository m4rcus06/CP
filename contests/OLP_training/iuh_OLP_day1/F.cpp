#include <bits/stdc++.h>
using namespace std;

void solve_small(int n, vector <long long> a) {
    long long mx = *max_element(a.begin(), a.end());
    vector <long long> f(mx + 1);
    for (int i = 1; i <= mx; ++i) {
        for (int j = i; j <= mx; j += i) f[j] += i;
    }

    for (int i = 0; i < n; ++i) {
        cout << f[a[i]] << ' ';
    }
    cout << '\n';
}

void solve_large(int n, vector <long long> a) {
    long long mx = a.back();
    long long r = sqrt(mx);
    while ((long long) r * r > mx) r--;
    while ((long long) (r + 1) * (r + 1) <= mx) r++;

    vector <int> primes;
    vector <bool> isPrime(r + 5, true);
    for (long long i = 2; i <= r; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (long long j = i * i; j <= r; j += i) isPrime[j] = false;
        }
    }
    //cerr << "YO" << endl;

    vector <long long> res(n, 1);
    long long O = a[0];
    for (long long p : primes) {
        if (p * p > mx) break;

        long long s = max(p, (O + p - 1) / p * p);
        for (long long j = s; j <= mx; j += p) {
            long long idx = j - O;

            int cnt = 0;
            while (a[idx] % p == 0) {
                cnt++;
                a[idx] /= p;
            }

            long long sum = 0, pw = 1;
            for (int k = 0; k <= cnt; ++k) {
                sum += pw;
                pw *= p;
            }
            res[idx] *= sum;
        }
    }

    for (int i = 0; i < n; ++i) {
        if (a[i] > 1) res[i] *= (1 + a[i]);
        cout << res[i] << ' ';
    }
    cout << '\n';
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    vector <long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    long long mx = *max_element(a.begin(), a.end());
    if (n <= 1e5 && mx <= int(1e6)) {
        solve_small(n, a);
    } else {
        solve_large(n, a);
    }
    return 0;
}