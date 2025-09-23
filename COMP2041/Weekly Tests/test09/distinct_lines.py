#!/usr/bin/env python3

from sys import argv, stdin
from re import sub

n = int(argv[1])
lines = {}

count = 0
for line in map(str.rstrip, stdin):
    count += 1
    line = sub(r"\s", "", line)
    line = line.lower()
    lines[f"{line}"] = True

    if len(lines) == n:
            print(f"{n} distinct lines seen after {count} lines read.")
            break
else:
    print(f"End of input reached after {count} lines read - {n} different lines not seen.")