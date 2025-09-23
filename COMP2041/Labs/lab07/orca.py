#!/usr/bin/env python3

import sys

n = 0
for file in sys.argv[1:]:
    try:
        with open(file, encoding="utf-8") as f:
            for line in f:
                try:
                    line = line.strip()
                    date, count, species = line.split(maxsplit=2)
                    if species == "Orca":
                        n += int(count)
                except ValueError:
                    pass
    except OSError as e:
        print(
            f"{sys.argv[0]}: error: couldn't open {e.filename}: {e.strerror}",
            file=sys.stderr,
        )
        sys.exit(1)

print(n, "Orcas reported")