#!/bin/bash
# a. even or odd
read -p "a) number: " n
((n%2))&&echo odd||echo even
# b. leap year
read -p "b) year: " y
((y%400==0||(y%4==0&&y%100)))&&echo leap||echo not leap
# c. factorial
read -p "c) number: " n
f=1
for((i=2;i<=n;i++));do ((f*=i));done
echo $f
# d. swap two integers
read -p "d) two integers: " a b
t=$a;a=$b;b=$t
echo "$a $b"
# e. split and join a string
read -p "e) string: " s
read -p "split delimiter: " d
read -p "join delimiter: " j
IFS=$d read -ra arr<<<"$s"
printf "%s\n" "${arr[@]}"
(IFS=$j;echo "${arr[*]}")
