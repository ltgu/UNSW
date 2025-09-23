#!/usr/bin/env python3

from sys import argv

with open(argv[1], "r") as f:
    lines = f.readlines()
    lines.sort()
    lines.sort(key=len)
    print("".join(lines), end="")