#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import sys
import psycopg2

subject_query = """
SELECT code, title
FROM Subjects
WHERE code = %s
"""

marks_query = """
WITH TermMarks AS (
    SELECT t.code as code,
            t.starting,
            ROUND(AVG(e.mark), 2) as avg_mark
    FROM Subjects s
        JOIN Courses c ON s.id = c.subject
            JOIN Terms t ON c.term = t.id
                JOIN Course_enrolments e ON c.id = e.course
    WHERE s.code = %s
        AND e.mark IS NOT NULL
    GROUP BY t.code, t.starting
    HAVING AVG(e.mark) IS NOT NULL
    ORDER BY t.starting
)
SELECT code, avg_mark
FROM TermMarks
ORDER BY starting;
"""

def get_run(data):
    if not data:
        return []

    # get all sequences
    sequences = []
    current = [data[0]]

    for i in range(1, len(data)):
        if data[i][1] > current[-1][1]:
            current.append(data[i])
        else:
            if len(current) > 1:
                sequences.append(current[:])
            current = [data[i]]

    if len(current) > 1:
        sequences.append(current)

    if not sequences:
        return []

    # find the longest sequences
    max_len = max(len(seq) for seq in sequences)
    longest_sequences = [seq for seq in sequences if len(seq) == max_len]

    # if multiple sequences of same length, take the latest one
    if len(longest_sequences) > 1:
        return longest_sequences[-1]
    return longest_sequences[0]

def main():
    if len(sys.argv) != 2:
        print("Usage: ./q2.py <SubjectCode>")
        sys.exit(1)
    subject_code = sys.argv[1]

    try:
        conn = psycopg2.connect(dbname="mymyunsw")
        cur = conn.cursor()

        cur.execute(subject_query, [subject_code])

        # check subject exists
        subject = cur.fetchone()
        if not subject:
            print(f"Subject {subject_code} not found.")
            sys.exit(1)

        subject_title = subject[1]

        cur.execute(marks_query, [subject_code])
        term_data = cur.fetchall()

        # get longest sequence
        longest_seq = get_run(term_data)

        if not longest_seq or len(longest_seq) < 2:
            print(f"No increasing run found for {subject_code}.")
        else:
            print(f"{subject_code} ({subject_title}):")
            sequence = " -> ".join(f"{term}({avg})" for term, avg in longest_seq)
            print(sequence)

    except psycopg2.Error as err:
        print("database error: ", err)

    finally:
        if "cur" in locals():
            cur.close()
        if "conn" in locals():
            conn.close

if __name__ == "__main__":
    main()