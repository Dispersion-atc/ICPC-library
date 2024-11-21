#### ディレクトリ構成図
~ (user directory)        \
├── ranche/               \
│   ├── run.sh            \
│   ├── (naive.py)        \
│   ├── (sol.cpp)         \
│   └── (gen.py)          \
├── library/              \
│   └── template.hpp      \
├── sample/               \
│   └── (A)/              \
│       ├── (sample1.in)  \
│       └── (sample1.ans) \
├── [a-z].cpp             \
├── check.sh              \
└── .bashrc               

#### 初動ですべきこと
- エディタを開き auto save を on にする
- コマンドで `cd ~` と打ち user ディレクトリまで潜る
- user ディレクトリ直下に .bashrc を作成し, 次を記述する
```bash
alias gxx='g++ -std=gnu++20 -O2 -Wall -Wextra -ftrapv -fsanitize=undefined -D_GLIBCXX_DEBUG'
```

- ranche, library フォルダを作成する
- library 内に template.hpp を作成し写経する
- check.sh を書く
```bash
gxx='g++ -std=gnu++20 -O2 -Wall -Wextra -ftrapv -fsanitize=undefined -D_GLIBCXX_DEBUG'
if ! $gxx $1.cpp; then
  echo CE
  exit
fi
c=${1:0:1}
for f in sample/${c^}/*.in; do
  if ! ./a.out < $f > temp; then
    echo RE on $f
    exit
  fi
  if ! diff ${f/in/ans} temp; then
    echo WA on $f
    exit
  fi
  echo passed $f
done
echo AC for sample
```

- (時間があれば) run.sh を写経する
```bash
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
```
