#!/usr/bin/env python3
import sys
import re
import psycopg2
from helpers import get_student, get_program, get_stream, get_student_courses, UNRESOLVED_GRADES, FAIL_GRADES, SORT_ORDER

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

first_stream_query = """
SELECT s.code
FROM Requirements r
    JOIN Streams s ON r.acadobjs LIKE '%' || s.code || '%'
WHERE r.for_program = (SELECT id FROM Programs WHERE code::integer = %s)
    AND r.rtype = 'stream'
ORDER BY r.id
LIMIT 1
"""

validate_stream_query = """
SELECT COUNT(*)
FROM Requirements r
WHERE r.for_program = (SELECT id FROM Programs WHERE code::integer = %prog_code)
    AND r.rtype = 'stream'
        AND r.acadobjs LIKE '%' || '%s' || '%'
"""

requirements_query = """
SELECT id, name, rtype, min_req, max_req, acadobjs
FROM Requirements
WHERE (for_program = (SELECT id FROM Programs WHERE code = %s)
        OR for_stream = (SELECT id FROM Streams WHERE code = %s))
ORDER BY
    CASE rtype
        WHEN 'core' THEN 1
        WHEN 'elective' THEN 2
        WHEN 'gened' THEN 3
        WHEN 'free' THEN 4
        ELSE 5
    END,
    CASE WHEN for_stream IS NOT NULL THEN 1 ELSE 2 END,
    id
"""

class Requirement:
    def __init__(self, id, name, rtype, min_req, max_req, acadobjs):
        self.id = id
        self.name = name
        self.rtype = rtype
        self.min_req = max_req if not min_req else min_req
        self.max_req = max_req if not max_req else max_req
        self.acadobjs = {}
        if acadobjs:
            for obj in acadobjs.split(","):
                self.acadobjs[str(obj)] = False
        self.completed_uoc = 0
        self.completed_courses = []

    def __repr__(self):
        return f"{self.name} ({self.rtype})"

    def check_complete(self):
        if (
            self.rtype == "uoc" or self.rtype == "elective"
            or self.rtype == "free" or self.rtype == "gened"
        ):
            if self.completed_uoc >= self.min_req:
                return True
        elif self.rtype == "core":
            for subject in self.acadobjs:
                if self.acadobjs[subject] == False:
                    break
            else:
                return True
        return False

    def allocate(self, code, uoc):
        if self.rtype == "core":
            # see if the course is in the required subjects
            # scuffed way of handling for optionals i.e. {MATH1131;MATH1141}
            try:
                course = next(k for k in self.acadobjs if code in k)
                if course:
                    if not self.acadobjs[course] and code not in self.completed_courses:
                        self.acadobjs[course] = True
                        self.completed_uoc += uoc
                        self.completed_courses.append(code)
                        return self.name
            except:
                return None
        elif self.rtype == "elective":
            # substituting # for elective requirements
            try:
                course = next(k for k in self.acadobjs if k.replace("#", "") in code)
                if course:
                    if code not in self.completed_courses and self.completed_uoc < self.min_req:
                        self.acadobjs[code] = True
                        self.completed_uoc += uoc
                        self.completed_courses.append(code)
                        return self.name
            except:
                return None
        elif self.rtype == "gened" or self.rtype == "free":
            if code not in self.completed_courses and self.completed_uoc < self.min_req:
                self.acadobjs[code] = True
                self.completed_uoc += uoc
                self.completed_courses.append(code)
                return self.name
        return None

def get_latest_program(cur, student_id):
    cur.execute(program_query, [student_id])
    return cur.fetchone()

def get_first_stream(cur, program_code):
    cur.execute(re.sub(r"%s", program_code, first_stream_query))
    result = cur.fetchone()
    if result:
        return result[0]
    else:
        return None

def validate_stream(cur, program_code, stream_code):
    query = re.sub(r"%prog_code", program_code, validate_stream_query)
    query = re.sub(r"%s", stream_code, query)
    cur.execute(query)
    return cur.fetchone()[0] > 0

def get_requirements(cur, program_code, stream_code):
    cur.execute(requirements_query, [program_code, stream_code])
    return [Requirement(*row) for row in cur.fetchall()]

def print_remaining(cur, requirements):
    cur.execute("SELECT code, title, uoc FROM Subjects")
    rows = cur.fetchall()
    subjects = {row[0]: row[1:] for row in rows}

    for req in requirements:
        if req.rtype == "core":
            remaining_courses = []
            remaining_uoc = 0

            for course in req.acadobjs:
                # skip if req met
                if req.acadobjs[course]:
                    continue
                # if optionals, split and count uoc req from the first one
                # assuming that uocs are equal
                if re.search(r".{8};.{8}", course):
                    course = course.replace("{", "")
                    course = course.replace("}", "")
                    courses = course.split(";")
                    remaining_uoc += subjects[courses[0]][1]
                    remaining_courses.append(course)
                else:
                    remaining_uoc += subjects[course][1]
                    remaining_courses.append(course)

            if len(remaining_courses) > 0:
                print(f"Need {remaining_uoc} more UOC for {req.name}")

            for course in remaining_courses:
                if re.search(r".{8};.{8}", course):
                    courses = course.split(";")
                    print(f"- {courses[0]} {subjects[courses[0]][0]}\n  or {courses[1]} {subjects[courses[1]][0]}")
                else:
                    print(f"- {course} {subjects[course][0]}")

        elif req.rtype == "stream" or req.rtype == "uoc":
            continue
        else:
            remaining_uoc = req.min_req - req.completed_uoc
            if remaining_uoc > 0:
                print(f"Need {remaining_uoc} more UOC for {req.name}")

def main():
    argc = len(sys.argv)
    if argc < 2:
      print(f"Usage: {sys.argv[0]} zID [Program Stream]")
      exit(1)
    zid = sys.argv[1]
    if zid[0] == 'z':
        zid = zid[1:8]
    digits = re.compile("^\d{7}$")
    if not digits.match(zid):
        print("Invalid zID")
        exit(1)

    prog_code = None
    strm_code = None

    if argc >= 3:
        prog_code = sys.argv[2]
    if argc >= 4:
        strm_code = sys.argv[3]

    try:
        conn = psycopg2.connect("dbname=mymyunsw")
        cur = conn.cursor()

        stu_info = get_student(conn,zid)
        if not stu_info:
            print(f"Invalid student id {zid}")
            exit(1)

        student_id, zid, family_name, given_names, full_name, origin = stu_info

        # header
        print(f"{zid} {family_name}, {given_names}")

        if prog_code:
            prog_info = get_program(conn,prog_code)
            if not prog_info:
                print(f"Invalid program code {prog_code}")
                exit(1)

        if strm_code:
            strm_info = get_stream(conn,strm_code)
            if not strm_info:
                print(f"Invalid stream code {strm_code}")
                exit(1)

        if len(sys.argv) == 2:
            prog_info = get_latest_program(cur, student_id)
            prog_code = prog_info[0]
            strm_code = get_first_stream(cur, prog_code)

            # second line of header
            print(f"{prog_code} {strm_code} {prog_info[1]}")

        elif len(sys.argv) == 3:
            strm_code = get_first_stream(cur, prog_code)
            # second line of header
            print(f"{prog_code} {strm_code} {prog_info[2]}")

        elif len(sys.argv) == 4:
            # second line of header
            print(f"{prog_code} {strm_code} {prog_info[2]}")
            if not validate_stream(cur, prog_code, strm_code):
                print(f"{strm_code} is not a stream in {prog_code}")
                sys.exit(1)

        # get reqs and courses
        requirements = get_requirements(cur, prog_code, strm_code)
        courses = get_student_courses(conn, student_id)
        completed_courses = []
        real_uoc = 0

        # print courses
        for course in courses:
            code, term, title, mark, grade, uoc, _, achieved_uoc, wam, attempted_uoc = course
            mark_str = f"{mark:>3}" if mark else "  -"
            grade_str = f"{grade:>2}" if grade else " -"
            uoc_string = f"{uoc:2d}uoc"

            req_name = ""

            if grade:
                if grade in UNRESOLVED_GRADES:
                    uoc_string = " unrs"
                elif grade in FAIL_GRADES:
                    uoc_string = " fail"
                else:
                    req_name = None
                    sorted_list = sorted(requirements, key=lambda x: SORT_ORDER.get(x.rtype, float("inf")))
                    for req in sorted_list:
                        if code in completed_courses:
                            break
                        req_name = req.allocate(code, uoc)
                        if req_name:
                            real_uoc += uoc
                            break
                    if not req_name:
                        uoc_string = " 0uoc"
                        req_name = "Could not be allocated"
                    else:
                        completed_courses.append(code)
            elif not mark:
                uoc_string = ""
                req_name = ""

            print(f"{code} {term} {title:<40s}{mark_str} {grade_str}  {uoc_string}  {req_name}")

        else:
            print(f"UOC done for this program and stream = {real_uoc}, WAM = {wam}")

        for req in requirements:
            if req.rtype == "elective":
                if not re.search(strm_code, req.name):
                    continue
            if req.rtype == "stream":
                if strm_code in req.acadobjs:
                    continue
            if req.rtype == "uoc":
                if achieved_uoc >= req.min_req:
                    continue
            if req.check_complete():
                continue
            break
        else:
            print("Eligible to graduate")
            exit(0)

        print_remaining(cur, requirements)

    except psycopg2.Error as err:
        print("database error: ", err)

    finally:
        if "cur" in locals():
            cur.close()
        if "conn" in locals():
            conn.close

if __name__ == "__main__":
    main()