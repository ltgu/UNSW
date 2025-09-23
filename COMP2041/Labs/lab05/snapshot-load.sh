#!/bin/dash

if [ "$#" != 1 ]
then
    echo "Usage: $0 <snapshot-number>" 1>&2
    exit 1
fi

i=$1

dir=".snapshot.$i"

if [ ! -d "$dir" ]
then
    echo "Unknown snapshot $i" 1>&2
    exit 1
fi

snapshot-save.sh

echo "Restoring snapshot $i"

cp -p "$dir"/* .