from scipy.optimize import milp, LinearConstraint

N, M = map(int, input().split())
C = list(map(int, input().split()))
A = list(map(int, input().split()))
L = [list(map(int, input().split())) for _ in range(M)]

mata = []

for m, l in enumerate(L):
    for i, v in enumerate(l):
        vec = [0] * (N + M)
        vec[i] = 1
        vec[N + m] = -(v - 1)
        mata.append(vec)

res = milp(
    c=C + [-a for a in A],
    bounds=([0] * (N + M), [4] * N + [1] * M),
    constraints=LinearConstraint(A=mata, lb=[0] * len(mata)),
    integrality=[1] * (N + M),
)

print(int(-res.fun))
