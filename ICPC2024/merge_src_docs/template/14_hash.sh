#!/bin/bash
# 標準入力から C++ ファイルを受け取り、コメント・空白を削除した文字列の MD5 ハッシュと元の行を出力する。
# C++ ファイルの最終行には改行を入れること！！
# bash ./this_script.sh < cppfile.cpp > output.txt で実行可能

while IFS= read -r line; do
    cleaned=$(echo "$line" | sed 's://.*$::' | tr -d '[:space:]')
    hash=$(echo -n "$cleaned" | md5sum | cut -c-3 | awk '{print $1}')
    echo "$hash : $line"
done