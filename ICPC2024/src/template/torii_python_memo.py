# 入力高速化
from sys import stdin

input = lambda: stdin.readline().rstrip()

# 再帰上限
import sys

sys.setrecursionlimit(3 * 10**5)

# 小数出力
print("{:.10f}".format(0.12345))  # 0.1234500000
