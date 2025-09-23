# COMP3311 21T3 Ass2 ... Python helper functions
# add here any functions to share between Python scripts
# you must submit this even if you add nothing

FAIL_GRADES = ("AF","FL","UF","E","F","E+","E-")
UNRESOLVED_GRADES = ("AS","AW","PW","NA","RD","NF","NC","LE","PE","WD","WJ")

SORT_ORDER = {"core": 0, "elective": 1, "gened": 2, "free": 3}

def get_program(db,code):
    cur = db.cursor()
    cur.execute("select * from Programs where code = %s",[code])
    info = cur.fetchone()
    cur.close()
    if not info:
        return None
    else:
        return info

def get_stream(db,code):
    cur = db.cursor()
    cur.execute("select * from Streams where code = %s",[code])
    info = cur.fetchone()
    cur.close()
    if not info:
        return None
    else:
        return info

def get_student(db,zid):
    cur = db.cursor()
    qry = """
    select p.*
    from   People p
           join Students s on s.id = p.id
    where  p.zid = %s
    """
    cur.execute(qry,[zid])
    info = cur.fetchone()
    cur.close()
    if not info:
        return None
    else:
        return info

def get_student_courses(db, student_id):
    cur = db.cursor()
    cur.execute("""
            WITH CourseDetails AS (
                SELECT s.code as course_code,
                        t.code as term,
                        LEFT(s.title, 40) as subject_title,
                        e.mark,
                        e.grade,
                        s.uoc,
                        t.starting
                FROM Course_enrolments e
                    JOIN Courses c ON e.course = c.id
                        JOIN Subjects s ON c.subject = s.id
                            JOIN Terms t ON c.term = t.id
                WHERE e.student = %s
                ORDER BY t.starting, s.code
            ),
            WAMCalc AS (
                SELECT
                    CASE
                        WHEN SUM(
                            CASE WHEN grade IN
                            ('HD','DN','CR','PS','XE','A','B','C','D','A+','B+','C+','D+','A-','B-','C-','D-','SY','EC','RC')
                            THEN uoc ELSE 0 END
                        ) IS NULL THEN 0
                        ELSE SUM(
                            CASE WHEN grade IN
                            ('HD','DN','CR','PS','XE','A','B','C','D','A+','B+','C+','D+','A-','B-','C-','D-','SY','EC','RC')
                            THEN uoc ELSE 0 END
                        )
                    END as total_achieved_uoc,
                    CASE
                        WHEN SUM(
                            CASE WHEN grade IN ('HD','DN','CR','PS','FL','AF','UF','E','F','E+','E-')
                            THEN uoc ELSE 0 END
                        ) = 0 THEN 0
                        ELSE ROUND(
                            CAST( SUM(
                                CASE WHEN grade IN ('HD','DN','CR','PS','FL','AF','UF','E','F','E+','E-')
                                THEN COALESCE(mark, 0) * uoc ELSE 0 END
                            ) AS NUMERIC )
                            /
                            SUM(
                                CASE WHEN grade IN ('HD','DN','CR','PS','FL','AF','UF','E','F','E+','E-')
                                THEN uoc ELSE 0 END
                            ),
                            3
                        )
                    END as wam,
                    SUM(
                        CASE WHEN grade IN ('HD','DN','CR','PS','FL','AF','UF','E','F','E+','E-')
                        THEN uoc ELSE 0 END
                    ) as total_attempted_uoc
                FROM CourseDetails
            )
            SELECT *,
                    (SELECT total_achieved_uoc FROM WAMCalc) as achieved_uoc,
                    (SELECT wam FROM WAMCalc) as wam,
                    (SELECT total_attempted_uoc FROM WAMCalc) as attempted_uoc
            FROM CourseDetails;
        """,
        [student_id]
    )
    info = cur.fetchall()
    cur.close()
    if not info:
        return None
    else:
        return info

