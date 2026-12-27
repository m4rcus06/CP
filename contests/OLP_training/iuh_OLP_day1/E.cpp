#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 df(i64 a, i64 b, i64 c, i64 x) {
    return 3LL * a * x * x + 2LL * b * x + c;
}

i64 f(i64 a, i64 b, i64 c, i64 d, i64 x) {
    return (i64) a * x * x * x + 
           (i64) b * x * x +
           (i64) c * x
           + d;
}

void solve() {
    i64 a, b, c, d;
    cin >> a >> b >> c >> d;
    if (a < 0) {
        a *= -1;
        b *= -1;
        c *= -1;
        d *= -1;
    }

    //ax^3 + bx^2 + cx + d
    //differentiate : 3ax^2 + 2bx + c
    //delta = 4b^2 - 12ac

    i64 df_delta = 4LL * b * b - 12LL * a * c;
    if (df_delta <= 0) {
        //1 nghiem
        int l = -10001, r = 10001;
        while (r - l > 1) {
            int mid = (l + r) >> 1;
            if (f(a, b, c, d, mid) >= 0) r = mid;
            else l = mid;
        }

        if (f(a, b, c, d, r) > 0) {
            cout << "NO" << '\n';
        } else {
            cout << r << '\n';
        }

    } else {
        i64 x0 = -2 * b / (2 * 3 * a);

        int Lx = -20001;
        {
            int l = -20001, r = x0 + 1;
            while (r - l > 1) {
                int mid = (l + r) >> 1;
                if (df(a, b, c, mid) <= 0) r = mid;
                else l = mid;
            }
            Lx = r;
        }

        int Rx = 20001;
        {
            int l = x0 - 1, r = 20001;
            while (r - l > 1) {
                int mid = (l + r) >> 1;
                if (df(a, b, c, mid) >= 0) r = mid;
                else l = mid;
            }
            Rx = r;
        }

        vector <int> ans;
        //tim nghiem 1
        {
            int l = -20001, r = Lx;
            while (r - l > 1) {
                int mid = (l + r) >> 1;
                if (f(a, b, c, d, mid) >= 0) r = mid;
                else l = mid;
            }
            if (f(a, b, c, d, r) == 0) ans.push_back(r);
        }
        //nghiem 2
        {
            int l = Lx, r = Rx;
            while (r - l > 1) {
                int mid = (l + r) >> 1;
                if (f(a, b, c, d, mid) >= 0) l = mid;
                else r = mid;
            }
            if (f(a, b, c, d, l) == 0) ans.push_back(l);
        }
        //nghiem 3
        {
            int l = Rx - 1, r = 20001;
            while (r - l > 1) {
                int mid = (l + r) >> 1;
                if (f(a, b, c, d, mid) >= 0) r = mid;
                else l = mid;
            }
            if (f(a, b, c, d, r) == 0) ans.push_back(r);
        }

        sort(ans.begin(), ans.end());
        ans.erase(unique(ans.begin(), ans.end()), ans.end());

        if (ans.empty()) {
            cout << "NO" << '\n';
            return;
        }
        for (auto x: ans) cout << x << ' ';
        cout << '\n';
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int tt;
    cin >> tt;
    while (tt--) solve();
    return 0;
}