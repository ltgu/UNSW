#!/usr/bin/env python3
import sys
import psycopg2

query = """
WITH schools AS (
    SELECT f.id as faculty_id, f.name as faculty_name,
        COUNT(DISTINCT s.id) as school_count
    FROM Orgunits f
        LEFT JOIN Orgunits s ON s.parent = f.id
            AND s.utype = 'school'
    WHERE f.utype = 'faculty'
    GROUP BY f.id, f.name
),
staff AS (
    SELECT f.id as faculty_id,
        COUNT(DISTINCT c.convenor) as staff_count
    FROM Orgunits f
        LEFT JOIN Orgunits u ON u.parent = f.id OR u.id = f.id
            LEFT JOIN Subjects sub ON sub.owner = u.id
                LEFT JOIN Courses c ON c.subject = sub.id
    WHERE f.utype = 'faculty'
        AND c.convenor IS NOT NULL
    GROUP BY f.id
)
SELECT s.faculty_name,
    s.school_count,
    COALESCE(fst.staff_count, 0) as staff_count
FROM schools s
    LEFT JOIN staff fst ON s.faculty_id = fst.faculty_id
ORDER BY s.faculty_name ASC;
"""

def main():
    try:
        conn = psycopg2.connect(dbname="mymyunsw")
        cur = conn.cursor()

        cur.execute(query)

        print(f"Faculty                                 #Schools #Staff")
        for row in cur.fetchall():
            faculty_name = row[0]
            school_count = row[1]
            staff_count = row[2]
            print(f"{faculty_name:<40}{school_count:>8}{staff_count:>7}")

    except psycopg2.Error as err:
        print("database error: ", err)

    finally:
        if "cur" in locals():
            cur.close()
        if "conn" in locals():
            conn.close

if __name__ == "__main__":
    main()