#include <httplib.h>

#include <iostream>

#include "base62.hpp"
#include "cache.hpp"
#include "store.hpp"
#include "url.hpp"

namespace {
Store& store() {
    thread_local Store s;
    return s;
}
Cache& cache() {
    thread_local Cache c(env("REDIS_HOST", "127.0.0.1"), std::stoi(env("REDIS_PORT", "6379")),
                         env("CACHE", "1") != "0");
    return c;
}
}  // namespace

int main() {
    mysql_library_init(0, nullptr, nullptr);
    httplib::Server server;
    const int threads = std::stoi(env("THREADS", "64"));
    server.new_task_queue = [threads] { return new httplib::ThreadPool(threads); };
    server.set_payload_max_length(4096);

    server.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("ok", "text/plain");
    });

    server.Post("/shorten", [](const httplib::Request& req, httplib::Response& res) {
        if (!is_valid_url(req.body)) {
            res.status = 400;
            res.set_content("invalid url", "text/plain");
            return;
        }
        res.status = 201;
        res.set_content(base62::encode(store().insert(req.body)), "text/plain");
    });

    server.Get(R"(/([0-9A-Za-z]+))", [](const httplib::Request& req, httplib::Response& res) {
        const std::string code = req.matches[1];
        const auto id = base62::decode(code);
        if (!id) { res.status = 404; return; }
        auto url = cache().get(code);
        if (!url) {
            url = store().find(*id);
            if (!url) { res.status = 404; return; }
            cache().put(code, *url);
        }
        res.set_redirect(*url, 302);
    });

    server.set_exception_handler(
        [](const httplib::Request&, httplib::Response& res, std::exception_ptr ep) {
            try {
                std::rethrow_exception(ep);
            } catch (const std::exception& e) {
                std::cerr << e.what() << '\n';
            }
            res.status = 500;
        });

    const int port = std::stoi(env("PORT", "8080"));
    std::cout << "listening on :" << port << std::endl;
    return server.listen("0.0.0.0", port) ? 0 : 1;
}
