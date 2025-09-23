#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import sys
import re
import psycopg2

def parse_uoc_expression(expr):
    # replace text expressions
    expr = expr.strip()
    expr = expr.replace("&&", " AND ")
    expr = expr.replace("||", " OR ")
    expr = re.sub(r"!(?!=)", " NOT ", expr)
    expr = re.sub(r"(>=|<=|!=|<>|=|>|<)", r" uoc \1 ", expr)
    return f"{expr}"

def parse_string_expression(expr, field):
    expr = expr.strip()
    expr = expr.replace("&&", " AND ")
    expr = expr.replace("||", " OR ")
    expr = expr.replace("!", " NOT ")

    # convert to ILIKE conditions
    # need to typecast careertype to text
    pattern = r"'([^']*)'+"
    def replace_string(match):
        return f"LOWER({field}::text) LIKE LOWER('%{match.group(1)}%')"

    expr = re.sub(pattern, replace_string, expr)
    return expr

def validate_expression(expr):
    # check for syntax errors
    if '&&&&' in expr or '||||' in expr:
        return False
    if re.search(r'[&|]{2}\s*[&|]{2}', expr):
        return False
    if re.search(r'[&|]{2}$', expr):
        return False
    if re.search(r'^[&|]{2}', expr):
        return False
    if expr.count('(') != expr.count(')'):
        return False
    # check for empty expressions
    if not expr.strip():
        return False
    return True

def validate_uoc(expr):
    # split each individual expression
    split = re.split(r"!(?!=)|&&|\|\|", expr)
    valid = True

    # ensure every operator has a number following
    for expression in split:
        if not expression.strip():
            continue
        if not re.search(r"^\s*([<>]=?|!=|=)\s*['\"]?([0-9]+)['\"]?\s*$", expression):
            valid = False
    return valid

def main():
    if len(sys.argv) != 2:
        print("Usage: ./q4.py <filter_expr>")
        sys.exit(1)

    filter_expr = sys.argv[1]

    conditions = []
    valid_fields = {'uoc', 'career', 'title', 'code'}

    for clause in filter_expr.split(';'):
        clause = clause.strip()
        if not clause:
            continue

        if ':' not in clause:
            print(f"Error: missing a \":\" in \"{clause}\"")
            sys.exit(1)

        field, expression = clause.split(':', 1)
        field = field.strip()

        if field not in valid_fields:
            print(f"Error: Unknown field \"{field}\"")
            sys.exit(1)

        if not validate_expression(expression):
            print(f"Error: The \"{field}\" expression is not evaluable")
            sys.exit(1)

        if field == 'uoc':
            if not validate_uoc(expression):
                print(f"Error: The \"{field}\" expression is not evaluable")
                sys.exit(1)
            sql_condition = parse_uoc_expression(expression)
        else:
            sql_condition = parse_string_expression(expression, field)

        conditions.append(f"{sql_condition}")

    if not filter_expr:
        print("Error: No filter conditions provided")
        sys.exit(1)

    try:
        conn = psycopg2.connect(dbname="mymyunsw")
        cur = conn.cursor()

        query = """
            SELECT code,
                CASE
                    WHEN LENGTH(title) > 55
                    THEN LEFT(title, 52) || '...'
                    ELSE title
                END as title,
                uoc,
                career
            FROM Subjects
            WHERE TRUE
        """

        for condition in conditions:
            query += f" AND ({condition})"

        query += " ORDER BY code"

        cur.execute(query)
        results = cur.fetchall()

        if not results:
            print("There are no subjects that match the conditions")
        else:
            print("Code      Title                                                    UoC    Career")
            for code, title, uoc, career in results:
                print(f"{code:<10}{title:<55}{uoc:>5}{career:>10}")

    except psycopg2.Error as err:
        print("database error: ", err)

    finally:
        if "cur" in locals():
            cur.close()
        if "conn" in locals():
            conn.close

if __name__ == "__main__":
    main()