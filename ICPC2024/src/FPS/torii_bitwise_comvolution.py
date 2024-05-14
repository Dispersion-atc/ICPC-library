def hadamard(a, m):
    ha = a.copy()
    for i in range(m):
        for j in range(1 << m):
            if (j >> i) & 1:
                k = j ^ (1 << i)
                ha[k], ha[j] = (ha[k] + ha[j]) % mod, (ha[k] - ha[j]) % mod
    return ha


def xor_convolution(a, b, n):
    ha = hadamard(a, n, mod)
    hb = hadamard(b, n, mod)
    hc = [(ha[i] * hb[i]) % mod for i in range(1 << n)]
    c = hadamard(hc, n, mod)

    inv2 = pow(2, mod - 2, mod)
    inv = pow(inv2, n, mod)
    return [i * inv % mod for i in c]


def subset_zeta_transform(a, n):
    # [1, 2, 3, 4, 5, 6, 7, 8] -> [1, 3, 4, 10, 6, 14, 16, 36]
    fa = a.copy()
    for i in range(n):
        for j in range(1 << n):
            if (j >> i) & 1 == 0:
                fa[j | (1 << i)] += fa[j]
    return [i % mod for i in fa]


def subset_mobius_transform(a, n):
    # [1, 2, 3, 4, 5, 6, 7, 8] -> [1, 1, 2, 0, 4, 0, 0, 0]
    fa = a.copy()
    for i in range(n):
        for j in range(1 << n):
            if (j >> i) & 1 == 0:
                fa[j | (1 << i)] -= fa[j]
    return [i % mod for i in fa]


def or_convolution(a, b, n):
    fa = subset_zeta_transform(a, n)
    fb = subset_zeta_transform(b, n)

    fc = [fa[i] * fb[i] for i in range(1 << n)]
    c = subset_mobius_transform(fc, n)
    return c


def superset_zeta_transform(a, n):
    # [7, 6, 5, 4, 3, 2, 1, 0] -> [28, 12, 10, 4, 6, 2, 1, 0]
    fa = a.copy()
    for i in range(n):
        for j in range(1 << n):
            if (j >> i) & 1 == 0:
                fa[j] += fa[j | (1 << i)]
    return [i % mod for i in fa]


def superset_mobius_transform(a, n):
    # [8, 7, 6, 5, 4, 3, 2, 1] -> [0, 0, 0, 4, 0, 2, 1, 1]
    fa = a.copy()
    for i in range(n):
        for j in range(1 << n):
            if (j >> i) & 1 == 0:
                fa[j] -= fa[j | (1 << i)]
    return [i % mod for i in fa]


def and_convolution(a, b, n):
    fa = superset_zeta_transform(a, n)
    fb = superset_zeta_transform(b, n)
    fc = [fa[i] * fb[i] % mod for i in range(1 << n)]
    c = superset_mobius_transform(fc, n)
    return c
