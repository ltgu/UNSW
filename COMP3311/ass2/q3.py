#!/usr/bin/env python3
import sys
import re
import psycopg2

from helpers import get_student_courses, FAIL_GRADES, UNRESOLVED_GRADES

# these could be converted to helper functions but eh

person_query = """
SELECT p.id, p.family_name, p.given_names, c.name as country_name,
        CASE WHEN st.id IS NOT NULL THEN 'student'
            WHEN sf.id IS NOT NULL THEN 'staff'
            ELSE 'none'
        END as role,
        st.status
FROM People p
    LEFT JOIN Students st ON p.id = st.id
        LEFT JOIN Staff sf ON p.id = sf.id
            LEFT JOIN Countries c ON p.origin = c.id
WHERE p.zid = %s
"""

program_query = """
WITH LatestEnrolment AS (
    SELECT pe.id, pe.program, t.starting
    FROM Program_enrolments pe
        JOIN Terms t ON pe.term = t.id
    WHERE pe.student = %s
    ORDER BY t.starting DESC, pe.id DESC
    LIMIT 1
)
SELECT p.code, p.name,
        string_agg(s.code, ' and ' ORDER BY s.code) as streams
FROM LatestEnrolment le
    JOIN Programs p ON le.program = p.id
        LEFT JOIN Stream_enrolments se ON le.id = se.part_of
            LEFT JOIN Streams s ON se.stream = s.id
GROUP BY p.code, p.name
"""

def main():
    if len(sys.argv) != 2:
        print("Usage: ./q3.py <zID>")
        sys.exit(1)

    zid = sys.argv[1]
    if zid[0] == 'z':
        zid = zid[1:8]

    digits = re.compile("^\d{7}$")
    if not digits.match(zid):
        print("Invalid zID")
        exit(1)

    try:
        conn = psycopg2.connect(dbname="mymyunsw")
        cur = conn.cursor()

        # check person exists
        cur.execute(person_query, [zid])
        person = cur.fetchone()
        if not person:
            print(f"No one has the zID {zid}.")
            sys.exit(1)

        # check not staff
        person_id, family_name, given_names, country, role, status = person
        if role == 'staff':
            print(f"{zid} {family_name}, {given_names} is a staff member, and not a student.")
            sys.exit(0)

        # check intl or domestic
        cur.execute(program_query, [person_id])
        program = cur.fetchone()
        student_type = "International" if status == 'INTL' else "Domestic"
        print(f"{zid} {family_name}, {given_names} ({student_type} student from {country})")
        if program:
            program_code, program_name, streams = program
            streams_str = f" ({streams})" if streams else ""
            print(f"{program_code} {program_name}{streams_str}")

        # get all courses and calculate uoc + wam
        courses = get_student_courses(conn, person_id)
        if courses:
            for course in courses:
                code, term, title, mark, grade, uoc, _, achieved_uoc, wam, attempted_uoc = course
                mark_str = f"{mark:>3}" if mark else "  -"
                grade_str = f"{grade:>2}" if grade else " -"
                uoc_string = f"{uoc:2d}uoc"

                if grade:
                    if grade in UNRESOLVED_GRADES:
                        uoc_string = " unrs"
                    elif grade in FAIL_GRADES:
                        uoc_string = " fail"
                elif not mark:
                    uoc_string = ""

                print(f"{code} {term} {title:<40s}{mark_str} {grade_str}  {uoc_string}")

            if attempted_uoc == 0:
                print(f"Total achieved UOC = {achieved_uoc}, Can't compute WAM")
            else:
                print(f"Total achieved UOC = {achieved_uoc}, WAM = {wam}")

    except psycopg2.Error as err:
        print("database error: ", err)

    finally:
        if "cur" in locals():
            cur.close()
        if "conn" in locals():
            conn.close

if __name__ == "__main__":
    main()