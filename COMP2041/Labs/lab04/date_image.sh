#!/bin/dash

for file in "$@"
do
    time=$(find . -name "$file" -printf "%t")
    time_text=$(echo "$time" | cut -d' ' -f2,3,4 | cut -d':' -f1,2)
    convert -gravity south -pointsize 36 -draw "text 0,10 '$time_text'" "$file" "$file"
    touch -d "$time" "$file"
done