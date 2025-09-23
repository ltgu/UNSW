import sys

in_file = open(sys.argv[1], 'r')
out = open(sys.argv[2], 'w')
lines = in_file.readlines()
lines.reverse()
for line in lines:
    print(line, file=out, end='')