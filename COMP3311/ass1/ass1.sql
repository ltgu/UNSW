-- COMP3311 T2 2025 ass1.sql
--
-- Name: Louie Tianle Gu
-- Student ID: z5419487

----------------------------------------------------------------
CREATE OR REPLACE VIEW Q1(player, born) AS
    SELECT name, birthday
    FROM Players
    WHERE birthday = (
        SELECT MIN(birthday)
        FROM Players
        WHERE birthday IS NOT NULL
    )
    ORDER BY name ASC
;

----------------------------------------------------------------
CREATE OR REPLACE VIEW Q2(team, country, total_matches) AS
    SELECT
        t.id AS team,
        t.country,
        COUNT(DISTINCT i.match) AS total_matches
    FROM Teams t
        JOIN Involves i ON t.id = i.team
    GROUP BY t.id, t.country
    HAVING COUNT(DISTINCT i.match) >= 5
    ORDER BY total_matches DESC, team ASC
;

----------------------------------------------------------------
CREATE OR REPLACE VIEW Q3(player_id, player, goals_scored, first_goal_date) AS
    SELECT
        p.id AS player_id,
        p.name AS player,
        COUNT(g.scored_by) AS goals_scored,
        MIN(m.played_on) AS first_goal_date
    FROM Players p
        JOIN Goals g ON p.id = g.scored_by
            JOIN Matches m ON g.scored_in = m.id
    GROUP BY p.id, p.name
    HAVING COUNT(g.scored_in) >= 6
    ORDER BY goals_scored DESC, player ASC, player_id ASC
;

----------------------------------------------------------------
CREATE OR REPLACE VIEW Q4(player_id, player, yellow_cards, red_cards, discipline_score) AS
    SELECT
        p.id AS player_id,
        p.name AS player,
        COUNT(CASE WHEN c.card_type = 'yellow' THEN 1 END) AS yellow_cards,
        COUNT(CASE WHEN c.card_type = 'red' THEN 1 END) AS red_cards,
        COUNT(CASE WHEN c.card_type = 'red' THEN 1 END) * 5 +
        COUNT(CASE WHEN c.card_type = 'yellow' THEN 1 END) * 2 AS discipline_score
    FROM Players p
        JOIN Cards c ON p.id = c.given_to
    GROUP BY p.id, p.name
    HAVING COUNT(c.given_to) >= 2
    ORDER BY discipline_score DESC, player ASC, player_id ASC
;

----------------------------------------------------------------
CREATE OR REPLACE VIEW Q5(match_id, home_team, away_team, goals_for_each_team) AS
    WITH Home AS (
        SELECT m.id AS match_id, t.country AS home_team
        FROM Matches m
            JOIN Involves i ON m.id = i.match
                JOIN Teams t ON i.team = t.id
        WHERE i.is_home = TRUE
    ),
    Away AS (
        SELECT m.id AS match_id, t.country AS away_team
        FROM Matches m
            JOIN Involves i ON m.id = i.match
                JOIN Teams t ON i.team = t.id
        WHERE i.is_home = FALSE
    ),
    GoalsScored AS (
        SELECT
            m.id AS match_id,
            COUNT(CASE WHEN i.is_home THEN g.id END) AS home_goals,
            COUNT(CASE WHEN NOT i.is_home THEN g.id END) AS away_goals
        FROM Matches m
            JOIN Involves i ON m.id = i.match
                JOIN Goals g ON m.id = g.scored_in
                    JOIN Players p ON g.scored_by = p.id
                        JOIN Teams t ON p.member_of = t.id AND t.id = i.team
        GROUP BY m.id
        HAVING COUNT(m.id) > 4
    )
    SELECT
        h.match_id,
        h.home_team,
        a.away_team,
        CONCAT(s.home_goals, '-', s.away_goals) AS goals_for_each_team
    FROM Home h
        JOIN Away a ON h.match_id = a.match_id
            JOIN GoalsScored s ON h.match_id = s.match_id
    ORDER BY match_id ASC;
;

----------------------------------------------------------------
CREATE OR REPLACE VIEW Q6(match_id, score, yellow, red) AS
    WITH Home AS (
        SELECT m.id AS match_id, COUNT(g.id) AS home_goals
        FROM Matches m
            LEFT JOIN Involves i ON m.id = i.match AND i.is_home = true
                LEFT JOIN Players p ON p.member_of = i.team
                    LEFT JOIN Goals g ON g.scored_in = m.id AND g.scored_by = p.id
        GROUP BY m.id
    ),
    Away AS (
        SELECT m.id AS match_id, COUNT(g.id) AS away_goals
        FROM Matches m
            LEFT JOIN Involves i ON m.id = i.match AND i.is_home = false
                LEFT JOIN Players p ON p.member_of = i.team
                    LEFT JOIN Goals g ON g.scored_in = m.id AND g.scored_by = p.id
        GROUP BY m.id
    ),
    CardsGiven AS (
        SELECT
            given_in AS match_id,
            COUNT(CASE WHEN card_type = 'yellow' THEN 1 END) AS yellow_count,
            COUNT(CASE WHEN card_type = 'red' THEN 1 END) AS red_count
        FROM Cards
        GROUP BY given_in
    )
    SELECT
        m.id AS match_id,
        CONCAT(h.home_goals, '-', a.away_goals) AS score,
        c.yellow_count AS yellow,
        c.red_count AS red
    FROM Matches m
        JOIN Home h ON m.id = h.match_id
            JOIN Away a ON m.id = a.match_id
                JOIN CardsGiven c ON m.id = c.match_id
    WHERE ABS(h.home_goals - a.away_goals) <= 1
        AND c.yellow_count > 0
        AND c.red_count > 0
    ORDER BY (c.yellow_count + c.red_count) DESC, m.id ASC;
;

----------------------------------------------------------------
CREATE OR REPLACE VIEW Q7(match_id, winning_team, halftime_score, fulltime_score) AS
    WITH Home AS (
        SELECT m.id AS match_id, t.country
        FROM Matches m
            JOIN Involves i ON m.id = i.match
                JOIN Teams t ON i.team = t.id
        WHERE i.is_home = TRUE
    ),
    Away AS (
        SELECT m.id AS match_id, t.country
        FROM Matches m
                JOIN Involves i ON m.id = i.match
                    JOIN Teams t ON i.team = t.id
        WHERE i.is_home = FALSE
    ),
    Halftime AS (
        SELECT
            m.id AS match_id,
            COUNT(CASE WHEN i.is_home THEN g.id END) AS home,
            COUNT(CASE WHEN NOT i.is_home THEN g.id END) AS away
        FROM Matches m
            JOIN Involves i ON m.id = i.match
                JOIN Players p ON p.member_of = i.team
                    LEFT JOIN Goals g ON g.scored_in = m.id
                        AND g.scored_by = p.id
                        AND g.time_scored <= 45
        GROUP BY m.id
    ),
    Fulltime AS (
        SELECT
            m.id AS match_id,
            COUNT(CASE WHEN i.is_home THEN g.id END) AS home,
            COUNT(CASE WHEN NOT i.is_home THEN g.id END) AS away
        FROM Matches m
            JOIN Involves i ON m.id = i.match
                JOIN Players p ON p.member_of = i.team
                    LEFT JOIN Goals g ON g.scored_in = m.id
                        AND g.scored_by = p.id
        GROUP BY m.id
    )
    SELECT
        ft.match_id,
        CASE
            WHEN ft.home > ft.away THEN h.country
            ELSE a.country
        END AS winning_team,
        CONCAT(ht.home, '-', ht.away) AS halftime_score,
        CONCAT(ft.home, '-', ft.away) AS fulltime_score
    FROM Fulltime ft
        JOIN Halftime ht ON ft.match_id = ht.match_id
            JOIN Home h ON ft.match_id = h.match_id
                JOIN Away a ON ft.match_id = a.match_id
    WHERE
        (ft.home > ft.away AND ht.home < ht.away) OR
        (ft.away > ft.home AND ht.away < ht.home)
    ORDER BY ft.match_id ASC;
;

----------------------------------------------------------------

CREATE OR REPLACE FUNCTION Q8(search_term text) RETURNS SETOF TEXT
LANGUAGE plpgsql AS $$
    BEGIN
    RETURN QUERY
    WITH Stat AS (
        SELECT
            p.id,
            p.name,
            t.country,
            p.position,
            COUNT(DISTINCT g.id) AS goals,
            COUNT(DISTINCT c.id) AS cards
        FROM Players p
            JOIN Teams t ON p.member_of = t.id
                LEFT JOIN Goals g ON p.id = g.scored_by
                    LEFT JOIN Cards c ON p.id = c.given_to
        WHERE LOWER(p.name) LIKE LOWER(CONCAT('%', search_term, '%'))
        GROUP BY p.id, p.name, t.country, p.position
    )
    SELECT
        CONCAT(
            s.name, ' | ',
            s.country, ' | ',
            s.position, ' | ',
            s.goals, ' | ',
            s.cards
        )
    FROM Stat s
    ORDER BY s.goals DESC, s.name ASC, s.id ASC;
END;
$$;

----------------------------------------------------------------

CREATE OR REPLACE FUNCTION Q9(_match_id INTEGER) RETURNS TEXT
LANGUAGE plpgsql AS $$
    DECLARE
        result TEXT;
        header TEXT;
        home_id INTEGER;
        away_id INTEGER;
        home_country TEXT;
        away_country TEXT;
        home_goals_ht INTEGER;
        away_goals_ht INTEGER;
        home_goals_ft INTEGER;
        away_goals_ft INTEGER;
        winner TEXT;
        e RECORD;
    BEGIN
        IF NOT EXISTS(SELECT 1 FROM Matches WHERE id = _match_id) THEN
            RETURN CONCAT('Match ID ', _match_id, ' not found.');
        END IF;

        -- Select home team
        SELECT i.team, t.country INTO home_id, home_country
        FROM Matches m
            JOIN Involves i ON m.id = i.match AND i.is_home = true
                JOIN Teams t ON i.team = t.id
        WHERE m.id = _match_id;

        -- Select away team
        SELECT i.team, t.country INTO away_id, away_country
        FROM Matches m
            JOIN Involves i ON m.id = i.match AND i.is_home = false
                JOIN Teams t ON i.team = t.id
        WHERE m.id = _match_id;

        -- Calculate half-time score
        SELECT
            COUNT(CASE WHEN i.is_home THEN 1 END),
            COUNT(CASE WHEN NOT i.is_home THEN 1 END)
        INTO home_goals_ht, away_goals_ht
        FROM Goals g
            JOIN Players p ON g.scored_by = p.id
                JOIN Involves i ON i.match = _match_id AND i.team = p.member_of
        WHERE g.scored_in = _match_id AND g.time_scored <= 45;

        -- Calculate full-time score
        SELECT
            COUNT(CASE WHEN i.is_home THEN 1 END),
            COUNT(CASE WHEN NOT i.is_home THEN 1 END)
        INTO home_goals_ft, away_goals_ft
        FROM Goals g
            JOIN Players p ON g.scored_by = p.id
                JOIN Involves i ON i.match = _match_id AND i.team = p.member_of
        WHERE g.scored_in = _match_id AND g.time_scored <= 90;

        SELECT
            CONCAT(
                '[', m.city, ', ', m.played_on, '] ',
                home_country, ' (Team ', home_id, ') vs ',
                away_country, ' (Team ', away_id, ')'
            )
        INTO header FROM Matches m WHERE m.id = _match_id;

        result := CONCAT(
            header, E'\n',
            'Half-time: ', home_goals_ht, '-', away_goals_ht, E'\n'
            'Full-time: ', home_goals_ft, '-', away_goals_ft, E'\n'
        );

        IF NOT EXISTS(
            SELECT 1 FROM (
                SELECT time_scored FROM Goals WHERE scored_in = _match_id
                UNION
                SELECT time_given FROM Cards WHERE given_in = _match_id
            )
        ) THEN
            result := CONCAT(result, 'No goals or cards occurred in this match.', E'\n');
        ELSE
            FOR e IN (

                -- Goals
                SELECT
                    g.time_scored AS time_occurred,
                    1 AS event_type,
                    g.rating AS sort_rating,
                    CONCAT('Minute ', g.time_scored, ': Goal (', g.rating, ') - ',
                        p.name, ' (', t.country, ', ', p.position, ')') AS event_text
                FROM Goals g
                    JOIN Players p ON g.scored_by = p.id
                        JOIN Teams t ON p.member_of = t.id
                WHERE g.scored_in = _match_id

                UNION ALL

                -- Cards
                SELECT
                    c.time_given AS time_occurred,
                    2 AS event_type,
                    c.card_type AS sort_rating,
                    CONCAT('Minute ', c.time_given, ': Card (', c.card_type, ') - ',
                        p.name, ' (', t.country, ', ', p.position, ')') AS event_text
                FROM Cards c
                    JOIN Players p ON c.given_to = p.id
                        JOIN Teams t ON p.member_of = t.id
                WHERE c.given_in = _match_id
                ORDER BY time_occurred ASC,
                    event_type ASC,
                    sort_rating ASC,
                    event_text ASC
            ) LOOP
                result := CONCAT(result, e.event_text, E'\n');
            END LOOP;
        END IF;

        -- Add match outcome
        result := CONCAT(
            result,
            CASE
                WHEN home_goals_ft = away_goals_ft THEN 'The match ended in a draw.'
                WHEN home_goals_ft > away_goals_ft THEN CONCAT(home_country, ' wins!')
                ELSE CONCAT(away_country, ' wins!')
            END,
            E'\n'
        );


        -- Determine winner and check for red cards
        IF home_goals_ft != away_goals_ft THEN
            winner := CASE
                WHEN home_goals_ft > away_goals_ft THEN home_country
                ELSE away_country
            END;

            -- Check if winner got red card
            IF EXISTS(
                SELECT 1
                FROM Cards c
                    JOIN Players p ON c.given_to = p.id
                        JOIN Teams t ON p.member_of = t.id
                WHERE c.given_in = _match_id
                    AND c.card_type = 'red'
                    AND t.country = winner
            ) THEN
                result := CONCAT(result, winner,
                        ' won despite ending up with less than 11 players!', E'\n'
                );
            END IF;

            -- Check for comeback
            IF (home_goals_ft > away_goals_ft AND home_goals_ht < away_goals_ht) OR
            (away_goals_ft > home_goals_ft AND away_goals_ht < home_goals_ht) THEN
                result := CONCAT(result, 'A stunning comeback occurred!', E'\n');
            END IF;
        END IF;

    RETURN result;

END;
$$;
