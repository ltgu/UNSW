#!/bin/dash

if test "$#" != 2
then
    echo "Usage: $0 <year> <course-prefix>" 1>&2
    exit 1
fi

if ! echo "$1" | grep -qE '^[0-9]+$' || [ "$1" -lt  2019 ] 2>/dev/null || [ "$1" -gt  2025 ] 2>/dev/null
then
    echo "$0: argument 1 must be an integer between 2019 and 2025" 1>&2
    exit 1
fi

spaces=$(env printf "%b" "\u00A0\u1680\u2000\u2001\u2002\u2003\u2004\u2005\u2006\u2007\u2008\u2009\u200A\u2028\u2029\u202F\u205F\u3000")

curl -Ls "https://handbook-proxy.cse.unsw.edu.au/current/api/search-all?searchType=advanced&siteId=unsw-prod-pres&query=&siteYear=$1" |
jq -r '.data.results[] | select(.contentTypeLabel == "Course" and (.lines[1] == "Undergraduate" or .lines[1] == "Postgraduate")) |
select(.code | test("^'"$2"'")) | (.code + " " + .title | gsub("[[:space:]'"${spaces}"']"; " "))' |
tr -s " " | sed "s/ $//" | sort | uniq