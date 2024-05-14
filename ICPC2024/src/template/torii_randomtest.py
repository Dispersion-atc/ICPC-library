import subprocess

command1 = ["g++", "c1.cpp", "-o", "a1"]
result1 = subprocess.run(command1)
command2 = ["g++", "c2.cpp", "-o", "a2"]
result2 = subprocess.run(command2)
if result1.returncode == result2.returncode == 0:
    print("compile success")

for i in range(0, 2):
    input_file = f"testcases/{i:04d}.txt"
    # C++コードを実行
    with open(input_file, "r") as infile:
        result1 = subprocess.run("./a1", stdin=infile, stdout=subprocess.PIPE)
    with open(input_file, "r") as infile:
        result2 = subprocess.run("./a2", stdin=infile, stdout=subprocess.PIPE)
    if result1.stdout == result2.stdout:
        print("AC", input_file)
    else:
        print("WA", input_file)
        print(result1.stdout)
        print(result2.stdout)
