-- 11. Titles of the five highest rated movies (in order) that Chadwick Boseman starred in, starting with the highest rated
SELECT title FROM movies, stars, people, ratings
WHERE people.id = stars.person_id
AND movies.id = stars.movie_id
AND stars.movie_id = ratings.movie_id
AND name = 'Chadwick Boseman' ORDER BY rating DESC LIMIT 5;


