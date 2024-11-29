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
- `mkdir library ranche sample`

- user ディレクトリ直下に alias.sh を作成し, `source alias.sh` で読み込む

- ranche, library フォルダを作成する
- library 内に template.hpp を作成し写経する

- check.sh を写経する
- (時間があれば) run.sh を写経する
