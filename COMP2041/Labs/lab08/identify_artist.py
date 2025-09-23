#!/usr/bin/env python3

from sys import argv
from re import split
from collections import Counter
from glob import glob
from pathlib import Path
from math import log

def toWords(input):
    return list(filter(None, split(r'[^a-zA-Z]', input)))

def main():
    lyric_counts = {}

    for file in sorted(glob('lyrics/*.txt')):
        with open(file) as f:
            words = toWords(f.read())
            words = list(map(str.lower, words))
            lyric_counts[Path(file).stem] = Counter(words)

    for file in argv[1:]:
        lyric_frequency = {}

        with open(file) as f:
            words = toWords(f.read())
            for artist, counts in lyric_counts.items():
                frequency = 0
                for word in words:
                    word = word.lower()
                    total = sum(counts.values())
                    frequency += log((counts[word] + 1) / total)
                lyric_frequency[artist] = frequency

        for artist, frequency in sorted(lyric_frequency.items(), key=lambda x: x[1], reverse=True):
            print(f"{file} most resembles the work of {artist.replace('_', ' ')} (log-probability={frequency:.1f})")
            break

if __name__ == "__main__":
    main()