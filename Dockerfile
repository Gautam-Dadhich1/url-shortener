FROM ubuntu:24.04 AS build
RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ cmake make git ca-certificates libmysqlclient-dev libhiredis-dev libgtest-dev
WORKDIR /app
COPY . .
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j && ctest --test-dir build

FROM ubuntu:24.04
RUN apt-get update && apt-get install -y --no-install-recommends libmysqlclient21 libhiredis1.1.0
COPY --from=build /app/build/shortener /usr/local/bin/shortener
USER nobody
EXPOSE 8080
CMD ["shortener"]
