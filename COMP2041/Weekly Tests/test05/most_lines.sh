#!/bin/dash

for file in "$@"
do
    echo "$(wc -l < "$file")" "$file"
done | sort -rn | cut -d' '  -f2- | head -1