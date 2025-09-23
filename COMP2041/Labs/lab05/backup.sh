#!/bin/dash

for file in "$@"
do
    if [ ! -f "$file" ]
    then
        continue
    fi

    i=0
    while [ -e ".$file.$i" ]
    do
        i=$((i + 1))
    done

    if cp "$file" ".$file.$i"
    then
        echo "Backup of '$file' saved as '.$file.$i'"
    else
        echo "Backup of '$file' failed"
        exit 1
    fi
done