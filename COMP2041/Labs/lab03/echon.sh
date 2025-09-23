#!/bin/dash

if test "$#" != 2
then
    echo "Usage: $0 <number of lines> <string>" 1>&2
    exit 1
fi

if ! test "$1" -ge 0  2>/dev/null
then
    echo "$0: argument 1 must be a non-negative integer" 1>&2
    exit 1
fi

line_count=0

while [ "${line_count}" -lt "$1" ]; do
    echo "$2"
    line_count=$((line_count + 1))
done

exit 0