#!/usr/bin/env python3

from sys import argv
from re import search

regex = argv[1]
file = argv[2]

with open(file, 'r') as f:
    for line in f:
        line = line.rstrip('\n')
        if search(regex, line): print(line)