#!/usr/bin/env python3

from sys import argv

with open(argv[1], "r") as f:
    lines = f.readlines()
    n = len(lines)
    if n == 0: pass
    elif n %2 == 1 : print(lines[n//2], end="")
    else:
        print(lines[(n//2) - 1], end="")
        print(lines[n//2], end="")