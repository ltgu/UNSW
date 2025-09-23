#!/usr/bin/env python3


import re, sys

word = sys.argv[1].lower()

count = 0
for line in sys.stdin:
    line = line.lower()
    words = re.findall(r"[a-zA-Z]+", line)
    for w in words:
            if w == word:
                count += 1

print(word, "occurred", count, "times")