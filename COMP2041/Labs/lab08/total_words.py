#!/usr/bin/env python3

import re, sys

count = 0
for line in sys.stdin:
    words = re.findall(r"[a-zA-Z]+", line)
    line_count = len(words)
    count += line_count

print(count, "words")