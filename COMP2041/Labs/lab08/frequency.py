#!/usr/bin/env python3

import glob
import re
import sys

frequency = {}
for pathname in glob.glob("lyrics/*"):
    artist = re.sub(r".*/", "", pathname)
    artist = re.sub(r".txt$", "", artist)
    artist = re.sub(r"_", " ", artist)
    frequency[artist] = {}
    with open(pathname, encoding="utf-8") as f:
        for line in f:
            line = line.lower()
            for word in re.findall(r"[a-z]+", line):
                if word not in frequency[artist]:
                    frequency[artist][word] = 0
                frequency[artist][word] += 1

for word in sys.argv[1:]:
    word = word.lower()
    for artist in sorted(frequency):
        if word in frequency[artist]:
            f = frequency[artist][word]
        else:
            f = 0
        n = sum(frequency[artist].values())
        print(f"{f:4}/{n:6} = {f/n:.9f} {artist}")