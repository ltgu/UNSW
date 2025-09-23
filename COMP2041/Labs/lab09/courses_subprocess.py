#!/usr/bin/env python3

import subprocess
import sys
import re

prefix = sys.argv[1]

url = f"http://www.timetable.unsw.edu.au/2024/{prefix}KENS.html"

proc = subprocess.run(['curl', '--location', '--silent', url], capture_output=True, text=True)

courses = []

for course in re.findall(rf"^.*{prefix}[0-9]{{4}}\.html.*$", proc.stdout, flags=re.MULTILINE):
    course = re.search(r"""<a href="(?P<code>[A-Z]{4}[0-9]{4})\.html">(?P<name>.*?)</a>""", course)
    code = course.group('code')
    name = course.group('name')
    if code != name:
        courses.append((code, name))

for code, name in sorted(set(courses)):
    print(f"{code} {name}")