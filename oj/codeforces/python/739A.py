def solve():
    n, m = map(int, input().split())
    l, r = [], []
    for i in range(m):
        lx, rx = map(int, input().split())
        l.append(lx)
        r.append(rx)
    
    min_length = min(r[i] - l[i] + 1 for i in range(m))
    ans = []
    for i in range(n):
        ans.append(i % min_length)
    
    print(min_length)
    print(*ans)

if __name__ == '__main__':
    solve()