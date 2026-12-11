-- Inserts 5,000,000 URLs (ids start at 100000 on an empty table).
USE shortener;
SET SESSION cte_max_recursion_depth = 1000000;
CREATE TABLE seed_k (n INT PRIMARY KEY);
INSERT INTO seed_k WITH RECURSIVE s(n) AS (SELECT 0 UNION ALL SELECT n + 1 FROM s WHERE n < 999) SELECT n FROM s;
INSERT INTO urls (long_url)
SELECT CONCAT('https://example.com/articles/', UUID())
FROM seed_k x JOIN seed_k y JOIN seed_k z WHERE z.n < 5;
DROP TABLE seed_k;
SELECT COUNT(*), MIN(id), MAX(id) FROM urls;
