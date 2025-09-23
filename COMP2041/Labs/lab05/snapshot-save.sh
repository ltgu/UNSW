#!/bin/dash

if [ "$#" != 0 ]; then
    echo "Usage: $0" 1>&2
    exit 1
fi

i=0
while [ -e ".snapshot.$i" ]
do
    i=$((i + 1))
done

echo "Creating snapshot $i"

dir=".snapshot.$i"
if ! mkdir "$dir"
then
    exit 1
fi

for file in *
do
    if [ -f "$file" ] &&
    [ "$file" != snapshot-save.sh ] &&
    [ "$file" != snapshot-load.sh ]
    then
        cp -p "$file" "$dir"
    fi
done