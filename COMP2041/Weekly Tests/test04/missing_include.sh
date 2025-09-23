#!/bin/dash

for file in "$@"
do
    includes=$(grep -E '^#include\s*"' "$file" | sed 's/[^"]*"//; s/"*$//')

    for include in $includes
    do
        if [ ! -r "$include" ]
        then
            echo "$include included into $file does not exist"
        fi
    done
done