from scipy.optimize import milp, LinearConstraint

H, W = 3, 21
C = 6
T = H * W * C
INF = int(1e9)

cnt = [32, 16, 8, 4, 2, 1]
w2 = [0, 1, 2, 3, 4, 5]

def calc_index(h : int, w : int, c : int):
    p = h * W + w
    return p * C + c

mata = []
upper_bound = []
lower_bound = []

# sum_{h,w} x(h, w, c) = cnt[c]
for c in range(C):
    vec = [0] * T
    ub = cnt[c]
    lb = 0  # OR lb = cnt[c]
    for h in range(H):
        for w in range(W):
            id = calc_index(h, w, c)
            vec[id] = 1
    
    mata.append(vec)
    upper_bound.append(ub)
    lower_bound.append(lb)

# sum_{c} x(h, w, c) = 1
for h in range(H):
    for w in range(W):
        vec = [0] * T
        ub = 1
        lb = 1
        for c in range(C):
            id = calc_index(h, w, c)
            vec[id] = 1
        
        mata.append(vec)
        upper_bound.append(ub)
        lower_bound.append(lb)

# 2*2 constraints
for h in range(H-1):
    for w in range(W-1):
        vec = [0] * T
        ub = INF
        lb = 5
        
        for i in range(h, h+2):
            for j in range(w, w+2):
                for c in range(C):
                    id = calc_index(i, j, c)
                    vec[id] = w2[c]
        
        mata.append(vec)
        upper_bound.append(ub)
        lower_bound.append(lb)

# Integer Programming
res = milp(
    c = [-1 for _ in range(T)], 
    bounds = ([0] * T, [1] * T), 
    constraints = LinearConstraint(A = mata, lb = lower_bound, ub = upper_bound),
    integrality = [1] * T,
)

print(res)
x = res.x
y = ["" for _ in range(W)]
for h in range(H):
    for w in range(W):
        t = -1
        for c in range(C):
            id = calc_index(h, w, c)
            if x[id] > 0.5:
                t = c
        
        if t == -1:
            y[w] += "--  "
        else:
            t2 = t
            y[w] += f"{t2:02}  "

for w in range(W):
    print(y[w])

