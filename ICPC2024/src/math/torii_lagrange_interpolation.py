def lagrange_interpolation(n, y, T):
    # f(i)=y_i (i=0,1,...,n) となる f について f(T) を O(n) で求める
    # lagrange_interpolation(4,[1,2,5,10,17],10) -> 101

    finv = [0] * (n + 1)
    fac = 1
    for i in range(1, n + 1):
        fac = fac * i % mod
    finv[n] = pow(fac, mod - 2, mod)
    for i in range(n - 1, -1, -1):
        finv[i] = finv[i + 1] * (i + 1) % mod

    T %= mod
    L = [1] * (n + 1)
    for i in range(n):
        L[i + 1] = L[i] * (T - i) % mod

    R = [1] * (n + 1)
    for i in range(n, 0, -1):
        R[i - 1] = R[i] * (T - i) % mod

    res = 0
    for i in range(n + 1):
        tmp = y[i] * L[i] % mod * R[i] % mod * finv[i] % mod * finv[n - i] % mod
        if (n - i) % 2 == 0:
            res += tmp
        else:
            res -= tmp

    return res % mod


def lagrange_interpolation2(n, x, y):
    # f(x_i)=y_i (i=0,1,...,n) となる f(x)=sum a_i x^i について a_i らを O(n^2) で求める
    # lagrange_interpolation2(4,[0,1,2,3,4],[1,2,5,10,17]) -> [1, 0, 1, 0, 0]
    for i in range(n + 1):
        res_inv = 1
        for j in range(n + 1):
            if i != j:
                res_inv *= x[i] - x[j]
                res_inv %= mod
        y[i] *= pow(res_inv, mod - 2, mod)
        y[i] %= mod

    dp = [0] * (n + 2)
    dp[0] = -1 * x[0]
    dp[1] = 1
    for i in range(1, n + 1):
        dp_new = [0] * (n + 2)
        dp_new[0] = dp[0] * (-x[i]) % mod
        for j in range(1, i + 2):
            dp_new[j] = (dp[j] * (-x[i]) + dp[j - 1]) % mod
        dp = dp_new

    x_inv = [pow(i, mod - 2, mod) for i in x]
    ans = [0] * (n + 1)
    for i in range(n + 1):
        if y[i] == 0:
            continue
        if x[i] == 0:
            for j in range(n + 1):
                ans[j] += dp[j + 1] * y[i]
                ans[j] %= mod
            continue
        pre = -dp[0] * x_inv[i] % mod
        ans[0] += pre * y[i]
        ans[0] %= mod
        for j in range(1, n + 1):
            ans[j] -= (dp[j] - pre) * x_inv[i] % mod * y[i]
            ans[j] %= mod
            pre = -1 * (dp[j] - pre) * x_inv[i] % mod
    return ans
