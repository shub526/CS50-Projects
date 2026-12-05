-- 13. Names of all people who starred in a movie in which Kevin Bacon also starred
SELECT
    name
FROM
    people
WHERE
    people.id IN (
        SELECT
            stars.person_id
        FROM
            stars
        WHERE
            movie_id IN (
                SELECT
                    stars.movie_id
                FROM
                    stars
                WHERE
                    stars.person_id = (
                        SELECT
                            id
                        FROM
                            people
                        WHERE
                            name = 'Kevin Bacon'
                            AND birth = 1958
                    )
            )
    )
    AND name != 'Kevin Bacon';
