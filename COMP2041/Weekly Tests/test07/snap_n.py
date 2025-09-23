#!/usr/bin/env python3

import sys
from collections import Counter

n = int(sys.argv[1])

counter = Counter()
for line in sys.stdin:
    line = line.rstrip("\n")
    counter[line] += 1
    if counter[line] == n:
        print("Snap:", line)
        break