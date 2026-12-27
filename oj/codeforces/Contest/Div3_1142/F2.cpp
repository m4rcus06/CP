/**
 * author:      marcus06
 * created:     22-12-2026 23:02:37
**/
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;
#define siz(x) ((int)(x).size())

#ifdef LOCAL
#include </home/marcus06/CP/Library/debug.h>
#else
#define debug(...)
#endif

using i64 = long long;
using u64 = unsigned long long;

const long long infty = 1e18 + 7;
const int MAXN = 3e5 + 5;

//USACO
class PersistentSegtree {
private:
	struct Node {
		int smol = 1E9;
		int l = 0, r = 0;
	};

	const int n;
	vector<Node> tree;
	int timer = 1;

	Node join(int l, int r) { return Node{min(tree[l].smol + tree[r].smol), l, r}; }

	int build(int tl, int tr, const vector<int> &arr) {
		if (tl == tr) {
			tree[timer] = {arr[tl], 0, 0};
			return timer++;
		}

		int mid = (tl + tr) / 2;
		tree[timer] = join(build(tl, mid, arr), build(mid + 1, tr, arr));

		return timer++;
	}

	int set(int v, int pos, int val, int tl, int tr) {
		if (tl == tr) {
			tree[timer] = {val, 0, 0};
			return timer++;
		}

		int mid = (tl + tr) / 2;
		if (pos <= mid) {
			tree[timer] = join(set(tree[v].l, pos, val, tl, mid), tree[v].r);
		} else {
			tree[timer] = join(tree[v].l, set(tree[v].r, pos, val, mid + 1, tr));
		}

		return timer++;
	}

	int range_min(int v, int ql, int qr, int tl, int tr) {
		if (qr < tl || tr < ql) { return 1E9; }
		if (ql <= tl && tr <= qr) { return tree[v].smol; }

		int mid = (tl + tr) / 2;
		return min(range_min(tree[v].l, ql, qr, tl, mid),
		       range_min(tree[v].r, ql, qr, mid + 1, tr));
	}

public:
	PersistentSegtree(int n, int MX_NODES) : n(n), tree(MX_NODES) {}
	int build(const vector<int> &arr) { return build(0, n - 1, arr); }
	int set(int root, int pos, int val) { return set(root, pos, val, 0, n - 1); }
	int range_min(int root, int l, int r) { return range_min(root, l, r, 0, n - 1); }

	int add_copy(int root) {
		tree[timer] = tree[root];
		return timer++;
	}
};

void solve() {
        int n;
    cin >> n;

    vector <int> x(n), h(n);
    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> h[i];
    }

    vector <i64> vals;
    for (int i = 0; i < n; ++i) {
        vals.push_back(x[i] + h[i]);
        vals.push_back(x[i] + h[i] + 1);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    auto get_id = [&](i64 x) -> int {
        return lower_bound(vals.begin(), vals.end(), x) - vals.begin() + 1;
    };

    PersistentSegTree st(sz, sz * 20);
    vector <int> tmp(sz, 1E9);
    st.build()
    vector <int> dp(n, 1E9);
    dp[0] = 0;

    for (int i = 1; i < n; ++i) {

    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tt = 1;
    cin >> tt;
    while (tt--) {
        solve();
    }

    return 0;
}