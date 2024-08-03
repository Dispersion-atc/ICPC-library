---
title: 便利な Linux コマンドたち
documentation_of: //src/data-structure/FastSet.hpp
---

## 参考資料など
- [yukicoder / shell](https://yukicoder.me/wiki/shell)
- [ITMedia / ulimit](https://atmarkit.itmedia.co.jp/ait/articles/1908/01/news031.html)
- [Qiita / time](https://qiita.com/tossh/items/659e5934e52b38183200)
- [TechFUL / compile option](https://triple-four.hatenablog.com/entry/20210623/1624458051)

## 使い方

「ulimit」はユーザーが使用できるリソースを制限する**Linux**コマンドである。
ファイルの最大サイズや、使用できるメモリ、同時に実行できるプロセス数などを制限できる。
書式は `ulimit [option] [value]` 。

競プロ範囲で使うものは
- `ulimit -a` : 現在設定されている値を全て表示する
- `ulimit -s unlimited` : スタックサイズの最大サイズを上限なしにする
    - スタックオーバーフロー（再帰が深い、巨大な配列をローカルに宣言したなどで発生）に対応できる可能性がある
- `ulimit -c unlimited` : コアファイルの最大サイズを上限なしにする
    - デバッグに使えるかも。あとで書きます

----

`time [command]` でコマンド `[command]` の実行にかかる時間を計測することができる。
たとえば `time ./a.out < input.txt > output.txt` のように使う。

基本的には `user` の出力を見るのが良さそう（`real` はファイル書き込みの時間まで含んでいる）

----

- `factor [N]` : N の素因数分解を返す。面白コマンド
  - `factor {a..b}` のように書けば、ある範囲の素数を効率的に見つけられる
- `diff [file name A] [file name B]` : 2 つのファイルの差分を比較する。出力一致を確かめるときに使えそう

コンパイル時オプション
- `g++ [file name A] -o [file name B]` : ファイル A をコンパイルして、実行ファイルの名前をファイル B にする
- `[command] < [input file] > [output file]` : ファイルを通して入出力を行う

実行時にエラーを吐かせるもの（コンパイル時に設定する）
- `-ftrapv` : 符号付き整数型の加減乗算でのオーバーフローを検知して abort する
- `-Wall -Wextra` : 変数の初期化忘れなどを警告する
- `-Wshadow` : 異なる深さのスコープで同じ変数の名前が使われていることを警告する

- `-fsanitize=address` : 配列外アクセス、メモリリークなどの検知
    - これを有効にするときは、デバッグ情報を追加するために `-fno-omit-frame-pointer -g` も同時にいれると良い
- `fsanitize=undefined` : 未定義動作の検出
    - ゼロ除算、null 参照などを検出する
- `-D _GLIBCXX_DEBUG` : 標準ライブラリでのエラーチェック
    - vectorの範囲外アクセスなどを検知


その他
- `[command A] && [command B]` : コマンド A が正常終了したときに限ってコマンド B を実行する。
    - たとえば、`g++ a.cpp && ./a.out` と書けば、コンパイル成功したときのみ実行される
- `[command A] | [command B]` : コマンド A の出力を入力として、コマンド B を実行する
    - ランダムチェックとかに使えそうだけど、1 ファイルで済ませる方が楽？


