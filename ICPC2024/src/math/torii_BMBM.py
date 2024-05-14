def berlekamp_massey(A):
    n = len(A)
    B, C = [1], [1]
    l, m, p = 0, 1, 1
    for i in range(n):
        d = A[i]
        for j in range(1, l + 1):
            d += C[j] * A[i - j]
            d %= mod
        if d == 0:
            m += 1
            continue
        T = C.copy()
        q = pow(p, mod - 2, mod) * d % mod
        if len(C) < len(B) + m:
            C += [0] * (len(B) + m - len(C))
        for j, b in enumerate(B):
            C[j + m] -= q * b
            C[j + m] %= mod
        if 2 * l <= i:
            B = T
            l, m, p = i + 1 - l, 1, d
        else:
            m += 1
    res = [-c % mod for c in C[1:]]
    return res


def bostan_mori(P, Q, N):
    # P(x)/Q(x) の x^N の係数を求める
    d = len(Q) - 1
    while N:
        t = [Q[i] if i & 1 == 0 else -Q[i] for i in range(d + 1)]
        P = convolution(P, t)[N & 1 :: 2]
        Q = convolution(Q, t)[0::2]
        N >>= 1

    res = P[0] * pow(Q[0], mod - 2, mod) % mod
    return res


def BMBM(A, k):
    # 線形漸化式が存在し，先頭のいくつかの項が A のとき，この数列の k 項目を求める
    # BMBM([1,1,2,3,5],10) -> 89
    C = berlekamp_massey(A)
    d = len(C)

    Q = [1] + [-c for c in C]
    P = convolution(Q, A)[:d]

    return bostan_mori(P, Q, k)
