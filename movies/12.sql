-- 12. Titles of all of movies in which both Jennifer Lawrence and Bradley Cooper starred
SELECT
    title
FROM
    movies
WHERE
    id IN (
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
                    name = 'Bradley Cooper'
            )
    )
    AND id IN (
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
                    name = 'Jennifer Lawrence'
            )
    );
