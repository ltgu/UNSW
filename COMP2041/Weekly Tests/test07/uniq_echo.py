#!/usr/bin/env python3

import sys

args = set()
for arg in sys.argv[1:]:
    if arg not in args:
        print(arg, end=" ")
        args.add(arg)

print()