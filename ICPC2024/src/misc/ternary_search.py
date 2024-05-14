def calc(mid):
    res = 0
    return res


def ternary_search(L, R):
    # 閉区間 [L:R] で最小値を探す
    l = L - 1
    r = R + 1
    while l + 3 < r:
        c1 = (l + l + r) // 3
        c2 = (l + r + r) // 3
        if calc(c1) < calc(c2):
            r = c2
        else:
            l = c1
    ans = 10**18
    for i in range(max(L, l), min(R + 1, r)):
        ans = min(ans, calc(i))
    return ans
