#!/bin/dash

cut -d '|' -f2,3 | sort | uniq | cut -d '|' -f2 | sed -E 's/[^,]+, ([^ ]+) .*/\1/' | sort