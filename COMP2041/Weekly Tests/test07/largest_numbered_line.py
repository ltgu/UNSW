#!/usr/bin/env python3

import sys
import re

lines = sys.stdin.readlines()
numbers = []
for line in lines:
    numbers.append(
        list(
            map(
                float,
                re.findall(
                    r'[+-]?(?:[0-9]+\.?[0-9]*|\.[0-9]+)',
                    line
                )
            )
        )
    )

maximums = []
for line in numbers:
    try:
        maximums.append(max(line))
    except ValueError:
        pass

try:
    maximums = max(maximums)
    for index, line in enumerate(numbers):
        if maximums in line:
            print(lines[index], end='')
except ValueError:
    pass