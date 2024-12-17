gxx='g++ -std=gnu++20 -O2 -Wall -Wextra -ftrapv -fsanitize=undefined -D_GLIBCXX_DEBUG'
if ! $gxx $1.cpp; then
  echo CE
  exit
fi

for f in sample/$1/*.in; do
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