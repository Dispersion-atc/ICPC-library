import random


def write(filename, n, a):
    with open(filename, "w") as f:
        f.write(str(n) + "\n")
        f.write(" ".join([str(i) for i in a]) + "\n")


for i in range(10):
    filename = f"{i:04d}.txt"
    n = random.randint(5, 10)
    a = [random.randint(1, 100) for i in range(n)]
    write(filename, n, a)
