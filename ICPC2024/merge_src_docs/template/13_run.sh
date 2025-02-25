echo "start"
g++ sol.cpp -o sol

if [ $? -ne 0 ]; then
  echo "failed"
  exit 1
fi

echo "compile end"
cnt=0
while true; do
  pypy3 gen.py > test.txt
  pypy3 naive.py < test.txt > naive.txt
  ./sol < test.txt > sol.txt
  ((cnt++))
  
  if cmp -s naive.txt sol.txt; then
    echo "test $cnt : AC"
  else
    echo "test $cnt : WA"
    diff out1.txt out2.txt
    break
  fi
done