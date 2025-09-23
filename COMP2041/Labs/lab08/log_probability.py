#!/usr/bin/env python3

import collections, glob, math, os, re, sys

frequency = {}
for pathname in glob.glob("lyrics/*.txt"):
    filename = os.path.basename(pathname)
    basename = os.path.splitext(filename)[0]
    artist = basename.replace("_", " ")
    with open(pathname, encoding="utf-8") as f:
        lyrics = f.read().lower()
    words = re.findall(r"[a-z]+", lyrics)
    frequency[artist] = collections.Counter(words)

for artist in sorted(frequency):
    probability = 0
    for word in sys.argv[1:]:
        count = frequency[artist][word.lower()]
        total = sum(frequency[artist].values())
        probability += math.log((count + 1) / total)
    print(f"{probability:10.5f} {artist}")