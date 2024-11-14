# ranche フォルダを作ってその中で作業する
# 
# ranche/
# ├── run.sh
# ├── naive.py
# ├── sol.cpp
# ├── gen.py
# ├── test.txt
# ├── out1.txt
# └── out2.txt

echo "Start"
g++ sol.cpp -o sol

if [ $? -ne 0 ]; then
    echo "Failed"
    exit 1
fi

echo "Compile End"

cnt=0

while true;do
  pypy3 gen.py > test.txt
  cnt=$((cnt+1))
  
  pypy3 naive.py < test.txt > out1.txt
  ./sol < test.txt > out2.txt
  
  if cmp -s out1.txt out2.txt; then
    echo "test $cnt : AC"
  else
    echo "test $cnt : WA"
    diff out1.txt out2.txt
    break
  fi
done