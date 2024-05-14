class PotentialUF:
    def __init__(self, n):
        self.n = n
        self.par = list(range(n))
        self.rank = [0] * n
        self.diff_weight = [0] * n  # 親との距離

    def find(self, x):
        if self.par[x] == x:
            return x
        else:
            r = self.find(self.par[x])
            self.diff_weight[x] += self.diff_weight[self.par[x]]
            self.par[x] = r
            return r

    # 根までの距離
    def weight(self, x):
        self.find(x)
        return self.diff_weight[x]

    def same(self, x, y):
        return self.find(x) == self.find(y)

    # weight(y)-weight(x)=w となるようにマージ
    def merge(self, x, y, w):
        w += self.weight(x)
        w -= self.weight(y)
        x = self.find(x)
        y = self.find(y)
        if x == y:
            assert w == 0
            return False
        if self.rank[x] < self.rank[y]:
            x, y = y, x
            w = -w
        if self.rank[x] == self.rank[y]:
            self.rank[x] += 1
        self.par[y] = x
        self.diff_weight[y] = w
        return True

    # x と y が同じグループにいるとき weight(y)-weight(x) を返す
    def diff(self, x, y):
        if not self.same(x, y):
            return None
        return self.weight(y) - self.weight(x)
