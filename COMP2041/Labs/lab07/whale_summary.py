#!/usr/bin/env python3

import re
import sys

whales = {}

for file in sys.argv[1:]:
    with open(file, encoding="utf-8") as f:
        for line in f:
                date, count, species = line.split(maxsplit=2)
                species = species.lower()
                species = species.strip()
                species = re.sub(r"\s+", " ", species)

                if species[-1] == "s":
                    species = species[:-1]

                if species not in whales:
                    whales[species] = [0, 0]

                whales[species][0] += 1
                whales[species][1] += int(count)

for species, (n_pods, n_individuals) in sorted(whales.items()):
    print(f"{species} observations: {n_pods} pods, {n_individuals} individuals")