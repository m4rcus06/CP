#include<bits/stdc++.h>
using namespace std;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

int rnd(int l, int r){
    return abs(rng() % (r - l + 1)) + l;
}

// Hàm này được dùng để tạo ra test
void generate_test(){
    n = rand(1, 10);
    Q = rand(1, 15);

    vector <int> parent(n + 1);
    for (int i = 2; i <= n; ++i) {
        parent[i] = rnd(1, i - 1);
    }

    vector <int> label(n + 1);
    for (int i = 1; i <= n; ++i) label[i] = i;
    
    vector <unsigned long long> vv(n + 1);
    for (int i = 1; i <= n; ++i) vv[i] = rng();
    sort(label.begin() + 1, label.end(), [&](int x, int y) {
        return vv[x] < vv[y];
    });

    //make queries
    int type1 = min(Q / 2, rnd(1, Q));
    int type2 = Q - type1;
    vector <pair <int, int>> queries;
    for (int i = 1; i <= type1; ++i) {
        //x c
        x = rnd(1, n);
        c = rnd(1, 1e5);
        queries.emplace_back(x, c);
    }
    for (int i = 1; i <= type2; ++i) {
        x = rnd(1, n);
        queries.emplace_back(x, -1);
    }

    vector <unsigned long long> vvv(queries.size());
    vector <int> ord(queries.size());
    iota(ord.begin(), ord.end(), 0);
    for (auto &x: vvv) x = rng();
    sort(ord.begin(), ord.end(), [&](int x, int y) {
        return vvv[x] < vvv[y];
    });

    //make tree
    cout << n << ' ' << Q << endl;
    for (int i = 2; i <= n; ++i) {
        int x = label[i], y = label[parent[i]];
        if (rnd(0, 1)) swap(x, y);
        cout << x << ' ' << y << '\n';
    }
    for (auto [x, y]: queries) {
        if (y != -1) {
            cout << 1 << " " << x << " " << y << endl;
        } else {
            cout << 2 << " " << x << endl;
        }
    }
}

signed main(){
    generate_test();
}