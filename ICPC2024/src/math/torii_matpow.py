def matmul(A, B):
    res = [[0] * len(B[0]) for _ in range(len(A))]
    for i, resi in enumerate(res):
        for k, aik in enumerate(A[i]):
            for j, bkj in enumerate(B[k]):
                resi[j] = (resi[j] + aik * bkj) % mod
    return res


def matpow(A, p):
    if p % 2:
        return matmul(A, matpow(A, p - 1))
    elif p > 0:
        b = matpow(A, p // 2)
        return matmul(b, b)
    else:
        return [[int(i == j) for j in range(len(A))] for i in range(len(A))]
