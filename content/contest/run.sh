#!/bin/bash
trap 'rm -f ./run.out ./run.out.txt' EXIT
g++ -O2 "$1/main.cpp" -o ./run.out || exit
for f in samples/"$1".in*;do
 s=${f#*.in};o=samples/"$1".out$s;./run.out<"$f">./run.out.txt;r=$?
 if [ $r -ne 0 ];then echo "$f: RE ($r)"
 elif diff -w ./run.out.txt "$o">/dev/null;then echo "$f: AC"
 else echo "$f: WA";printf 'Expected:\n%s\nGot:\n%s\n' "$(cat "$o")" "$(cat ./run.out.txt)"
 fi
done