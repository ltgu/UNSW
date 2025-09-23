#!/usr/bin/env python3

from sys import argv
from functools import reduce
from operator import mul
from statistics import mean as stat_mean, median as stat_median, mode as stat_mode

argv.pop(0)

args = list(map(int, argv))

count = len(args)
unique = len(set(args))
s = sum(args)
product = reduce(mul, args, 1)
minimum = min(args)
maximum = max(args)
mean = stat_mean(args)
median = stat_median(args)
mode = stat_mode(args)

print(f"count={count}")
print(f"unique={unique}")
print(f"minimum={minimum}")
print(f"maximum={maximum}")
print(f"mean={mean}")
print(f"median={median}")
print(f"mode={mode}")
print(f"sum={s}")
print(f"product={product}")