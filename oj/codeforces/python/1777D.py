import sys
input = sys.stdin.readline

MOD = 10**9 + 7

def solve():
    n = int(input())

    graph = [[] for _ in range(n)]
    for _ in range(n - 1):
        u, v = map(int, input().split())
        u -= 1
        v -= 1
        graph[u].append(v)
        graph[v].append(u)
    
    dfs_order = [0]
    parent = [-1] * n
    parent[0] = 0

    for u in dfs_order:
        for v in graph[u]:
            if parent[v] == -1:
                parent[v] = u
                dfs_order.append(v)

    height = [0] * n
    sum_height = 0
    for u in reversed(dfs_order):
        sum_height += height[u] + 1
        sum_height %= MOD

        p = parent[u]
        if p != u:
            if height[u] + 1 > height[p]:
                height[p] = height[u] + 1
                
    ans = sum_height * pow(2, n - 1, MOD) % MOD
    print(ans)

def main():
    numTest = int(input())
    for _ in range(numTest):
        solve()

if __name__ == '__main__':
    main()