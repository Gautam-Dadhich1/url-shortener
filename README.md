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
