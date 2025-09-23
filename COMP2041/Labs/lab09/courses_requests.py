#! /usr/bin/env python3

import requests
import bs4
import sys
import re

prefix = sys.argv[1]

url = f"http://www.timetable.unsw.edu.au/2024/{prefix}KENS.html"

soup = bs4.BeautifulSoup(requests.get(url).text, 'html5lib')

courses = []

for tag in soup.find_all('a'):
    code = tag.get('href', '')
    name = tag.text
    if re.fullmatch(r'[A-Z]{4}[0-9]{4}\.html', code) and code[:-5] != name:
        courses.append((code[:-5], name))

for code, name in sorted(set(courses)):
    print(f"{code} {name}")