#!/bin/dash

if test $# = 0
then
    echo "Usage $0: <files>" 1>&2
    exit 1
fi

for file in $@
do
    display "$file"
    echo -n "Address to e-mail this image to? "
    read email
    if test -n "$email"
    then
        echo -n "Message to accompany image? "
        read message
        echo "$message" | mutt -s "image" -a "$file" -e "set copy=no" -- "$email"
        echo "$file sent to $email"
    else
        echo "No email sent"
    fi
done