#!/usr/bin/env python3

import fileinput
import re

total = 0
for line in fileinput.input():
    for number in re.findall(r"\d+", line):
        total += int(number)
print(total)