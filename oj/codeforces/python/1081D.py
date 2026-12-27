n, m, k = map(int, input().split())
special_vertex = list(int(v) - 1 for v in input().split())

edges = []
for i in range(m):
    u, v, w = map(int, input().split())
    edges.append((u - 1, v - 1, w))
edges.sort(key = lambda edge: edge[2])

# DSU
parent = list(i for i in range(n))
special_count = [0] * n
def root(u: int) -> int:
    while u != parent[u]:
        parent[u] = parent[parent[u]]
        u = parent[u]
    return u

def unite(u: int, v: int) -> bool:
    u = root(u)
    v = root(v)
    if u == v:
        return False
    parent[v] = u
    special_count[u] += special_count[v]
    return True

for x in special_vertex:
    special_count[x] = 1

ans = 0
for u, v, w in edges:
    unite(u, v)
    if special_count[root(u)] == k:
        ans = w
        break
    
print(*list(ans for _ in range(k)))