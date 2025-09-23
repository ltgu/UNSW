#!/bin/dash

prefix="$1"

curl --location --silent "http://www.timetable.unsw.edu.au/2024/${prefix}KENS.html" |
grep -E "${prefix}[0-9]{4}\.html" |
sed '
    s/.*href="//
    s/.html">/ /
    s/<.*//
' |
grep -Ev "${prefix}[0-9]{4} ${prefix}[0-9]{4}$" | sort | uniq -w8