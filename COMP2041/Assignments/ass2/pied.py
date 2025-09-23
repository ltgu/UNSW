#!/usr/bin/env python3

import os, re, sys

usage_error = "usage: pied [-i] [-n] [-f <script-file> | <sed-command>] [<files>...]"
command_error = "pied: command line: invalid command"

def check_line(line, regex, exit_line, current_line):
    is_regex = False
    if regex != None:
        regex = regex[1:-1]
        is_regex = True

    if is_regex:
        if re.search(rf"{regex}", line) != None:
            return True
    else:
        if exit_line == None:
            return True
        elif int(current_line) == int(exit_line):
            return True

    return False

def substitute(sed, line):
    pattern = r"s(\S)(.*?)\1(.*?)\1(g?)"
    match = re.match(pattern, sed)

    original = match.group(2)
    replacement = match.group(3)
    global_flag = match.group(4)

    search_regex = re.compile(original)

    if global_flag == 'g':
        result = search_regex.sub(replacement, line)
    else:
        result = search_regex.sub(replacement, line, count=1)

    return(result)

def main():
    flag = ""
    command = ""

    flags = {
        "n": False,
        "f": False
    }

    line_arg = "([0-9]*?|\/[^\/]*\/|$)"
    sed_arg = "s/[^\/]*/[^\/]*/[g]*"

    # check correct args
    if len(sys.argv) == 1:
        sys.exit(usage_error)
    elif len(sys.argv) == 2:
        command = sys.argv[1]
        if re.search(r"^-.+", command) != None:
            sys.exit(usage_error)
    elif len(sys.argv) == 3 and re.search(r"^-.+", sys.argv[1]) != None:
        flag = sys.argv[1]
        command = sys.argv[2]
    else:
        sys.exit("pied: error")

    # check valid command line options and set options
    if flag != "" and re.search(r"^-[in]*", flag) == None:
        sys.exit(usage_error)
    elif flag != "":
        for f in flags:
            if re.search(f"{f}", flag) != None:
                flags[f] = True

    # check command is valid
    if re.search(rf"^({line_arg}([qpd]{{1}})|{sed_arg})|", command) == None:
        sys.exit(command_error)

    character = command[-1]

    # find the exit address. only at most 1 should be matched
    # with the other (s) being None type
    exit_line = re.search(r"^[0-9]+", command)
    if exit_line != None:
        exit_line = exit_line.group()
    regex = re.search(r"(^\/[^\/]*\/)", command)
    if regex != None:
        regex = regex.group()

    # handle substitute command if format is for substitute
    sed = re.search(rf"{sed_arg}", command)
    if sed != None:
        sed = sed.group()
        character = "s"

    current_line = 0
    for line in map(str.rstrip, sys.stdin):
        current_line += 1

        # special handling for delete
        if character == "d":
            if check_line(line, regex, exit_line, current_line):
                continue
        elif character == "s":
            if check_line(line, regex, exit_line, current_line):
                line = substitute(sed, line)

        # print input line if not -n
        if flags["n"] == False:
            print(line)

        # do actions when address
        if check_line(line, regex, exit_line, current_line):
            if character == "q":
                sys.exit()
            elif character == "p":
                print(line)

if __name__ == "__main__":
    main()