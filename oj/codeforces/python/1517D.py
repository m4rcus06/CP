def solve():
    n, m, k = map(int, input().split())

    def coords(i: int, j: int) -> int:
        return i * m + j

    graph = [[] for _ in range(n * m)]
    for i in range(n):
        exibits = list(map(int, input().split()))
        for j in range(m - 1):
            u = coords(i, j)
            v = coords(i, j + 1)
            graph[u].append((v, exibits[j]))
            graph[v].append((u, exibits[j]))

    for i in range(n - 1):
        exibits = list(map(int, input().split()))
        for j in range(m):
            u = coords(i, j)
            v = coords(i + 1, j)
            graph[u].append((v, exibits[j]))
            graph[v].append((u, exibits[j]))

    if k % 2 == 1:
        for i in range(n):
            ans = [-1] * m
            print(*ans)
        return

    k = k // 2
    num_nodes = n * m
    INF = 10**18

    dp = [0] * num_nodes
    ndp = [INF] * num_nodes
    for s in range(1, k + 1):
        for u in range(n * m):
            ndp[u] = min(dp[v] + w for v, w in graph[u])
        
        dp, ndp = ndp, dp
        ndp[:] = [INF] * num_nodes

    for i in range(n):
        print(*list(2 * dp[coords(i, j)] for j in range(m)))
    
       
solve()