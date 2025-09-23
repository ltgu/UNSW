import sys

file = open(sys.argv[2], 'r')
lines = file.readlines()
if len(lines) >= int(sys.argv[1]):
    print(lines[int(sys.argv[1]) - 1], end='')