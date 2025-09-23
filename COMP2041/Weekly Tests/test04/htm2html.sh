#!/bin/dash

for file in *.htm
do
    new="$file"l
    if [ -e "$new" ]
    then
        echo "$new exists" 1>&2
        exit 1
    else
        mv -- "$file" "$new"
    fi
done

exit 0