#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n, m, b, r;
    cin >> n >> m >> b >> r;

    vector <int> from(b);
    for (int i = 0; i < b; ++i) {
        cin >> from[i];
    }

    vector <int> to(r);
    for (int i = 0; i < r; ++i) {
        cin >> to[i];
    }

    vector <vector <int>> graph(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    queue <int> q;
    vector <int> dist(n + 1, -1);
    for (int i = 0; i < b; ++i) {
        q.push(from[i]);
        dist[from[i]] = 0;
    }

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v: graph[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    for (int i = 0; i < r; ++i) {
        cout << dist[to[i]] << ' ';
    }
    cout << '\n';
    return 0;
}