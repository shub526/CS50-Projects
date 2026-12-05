-- Keep a log of any SQL queries you execute as you solve the mystery.

-- Keep a log of any SQL queries you execute as you solve the mystery.

-- from this command we got time(10:15 am) , location(bakery) and three witnesses interview record by bakery
SELECT description FROM crime_scene_reports WHERE day = 28 AND month = 7 AND year = 2024 ;

--from this we get info about thief withdrawing some money from atm and
--they were planning to take the earliest flight out of Fiftyville tomorrow and they purchase the flight ticket.
SELECT * FROM interviews WHERE day = 28 AND month = 7 AND year = 2024 AND transcript LIKE '%bakery%';

--from this we get Account number
SELECT * FROM atm_transactions WHERE day = 28 AND month = 7 AND year = 2024 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw';

--from this we get person id from account number,license plate, passport number
SELECT * FROM people WHERE id IN
(SELECT person_id FROM bank_accounts WHERE account_number IN
(SELECT account_number FROM atm_transactions WHERE day = 28 AND month = 7 AND year = 2024 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw'));

--from this we get passengers passport number info
SELECT * FROM passengers WHERE flight_id IN
(SELECT id FROM flights WHERE day = 29 AND month = 7 AND year = 2024 AND hour = 8 AND origin_airport_id IN
(SELECT id FROM airports WHERE city = 'Fiftyville'));

--from this we get phone number
SELECT * FROM phone_calls WHERE day = 28 AND month = 7 AND year = 2024 AND duration < 60;

--from this we get license plate
SELECT * FROM bakery_security_logs WHERE day = 28 AND month = 7 AND year = 2024 AND hour = 10 AND activity = 'exit';

-- thief
SELECT name FROM people WHERE
id IN (SELECT id FROM people WHERE phone_number IN (SELECT caller FROM phone_calls WHERE day = 28 AND month = 7 AND year = 2024 AND duration < 60))
AND
id IN (SELECT id FROM people WHERE passport_number IN (SELECT passport_number FROM passengers WHERE flight_id IN
(SELECT id FROM flights WHERE day = 29 AND month = 7 AND year = 2024 AND hour = 8 AND origin_airport_id IN
(SELECT id FROM airports WHERE city = 'Fiftyville'))))
AND
id IN (SELECT id FROM people WHERE license_plate IN (SELECT license_plate FROM bakery_security_logs WHERE day = 28 AND month = 7 AND year = 2024 AND hour = 10 AND minute>15 AND minute<25 AND activity = 'exit'))
AND
id IN
(SELECT person_id FROM bank_accounts WHERE account_number IN
(SELECT account_number FROM atm_transactions WHERE day = 28 AND month = 7 AND year = 2024 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw'));

--thief friend
SELECT name FROM people WHERE phone_number IN
(SELECT receiver FROM phone_calls WHERE day = 28 AND month = 7 AND year = 2024 AND duration < 60 AND caller IN
(SELECT phone_number FROM people WHERE
id IN (SELECT id FROM people WHERE phone_number IN (SELECT caller FROM phone_calls WHERE day = 28 AND month = 7 AND year = 2024 AND duration < 60))
AND
id IN (SELECT id FROM people WHERE passport_number IN (SELECT passport_number FROM passengers WHERE flight_id IN
(SELECT id FROM flights WHERE day = 29 AND month = 7 AND year = 2024 AND hour = 8 AND origin_airport_id IN
(SELECT id FROM airports WHERE city = 'Fiftyville'))))
AND
id IN (SELECT id FROM people WHERE license_plate IN (SELECT license_plate FROM bakery_security_logs WHERE day = 28 AND month = 7 AND year = 2024 AND hour = 10 AND minute>15 AND minute<25 AND activity = 'exit'))
AND
id IN
(SELECT person_id FROM bank_accounts WHERE account_number IN
(SELECT account_number FROM atm_transactions WHERE day = 28 AND month = 7 AND year = 2024 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw'))));

--destination
SELECT city FROM airports WHERE id IN
(SELECT destination_airport_id FROM flights WHERE day = 29 AND month = 7 AND year = 2024 AND hour = 8 AND origin_airport_id IN
(SELECT id FROM airports WHERE city = 'Fiftyville'));
