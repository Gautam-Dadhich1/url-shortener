# URL Shortener

C++17 HTTP service with MySQL storage, a Redis cache-aside layer and Base62 short codes.

## API
- `POST /shorten` (body: the URL) returns the short code
- `GET /{code}` responds with a 302 redirect
- `GET /health`

## Run
    docker compose up --build
    curl -d https://example.com localhost:8080/shorten

## Build locally (macOS)
    brew install cmake mysql hiredis cpp-httplib googletest redis
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j
    ctest --test-dir build

Apply `schema.sql` to MySQL, then run `./build/shortener`.
Settings: `MYSQL_HOST/PORT/USER/PASSWORD/DATABASE`, `REDIS_HOST/PORT`, `PORT`, `THREADS`, `CACHE=0` to disable Redis.

## Load test
    k6 run loadtest/redirect.js

## Benchmark (5M URLs)
Seed an empty table with `mysql < loadtest/seed.sql`, then `k6 run loadtest/redirect_seeded.js`.
Results on one Mac (app, MySQL, Redis and k6 together), 50 virtual users, 30s:

| Traffic | Redis | req/s | avg | p95 |
|---|---|---|---|---|
| 80% to 10K hot links | off | 31.0K | 1.40 ms | 4.30 ms |
| 80% to 10K hot links | on | 28.7K | 1.59 ms | 3.99 ms |
| uniform | off | 24.1K | 1.82 ms | 5.61 ms |
| uniform | on | 13.4K | 3.43 ms | 8.59 ms |

Redis did not speed up this setup: a primary-key lookup in a local MySQL is already fast,
and a miss costs two extra round trips.
