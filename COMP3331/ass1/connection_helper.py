"""
    Header helper for Assignment 1
    Python 3
    coding: utf-8

    Author: Louie Tianle Gu (z5419487)
"""

# get each line of headers and load into dictionary
def get_headers(message, request):
    headers = {}
    for header in request:
        # ignore message and break on empty line
        if header == message:
            continue
        elif header == "":
            break

        # since headers are case insenstive, convert to lower
        # makes it easier to handle
        key, value = header.split(":", 1)
        key = key.lower()
        value = value.lower()
        headers[key] = value.strip()
    return headers