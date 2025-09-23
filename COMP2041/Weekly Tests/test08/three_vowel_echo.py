#!/usr/bin/env python3

from sys import argv
from re import search, I

words = []

for arg in argv[1:]:
    if (search(r'[aeiou]{3}', arg, flags=I)):
        if (arg[-1] == "\n"):
            arg = arg[:-1]
        words.append(arg)

print(' '.join(words))