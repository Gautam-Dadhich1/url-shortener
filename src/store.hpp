#pragma once
#include <mysql.h>

#include <cstdint>
#include <cstdlib>
#include <optional>
#include <stdexcept>
#include <string>

inline std::string env(const char* key, const char* fallback) {
    const char* v = std::getenv(key);
    return v ? v : fallback;
}

// MySQL-backed URL storage. One instance per thread.
class Store {
public:
    Store() { connect(); }
    ~Store() { close(); }
    Store(const Store&) = delete;
    Store& operator=(const Store&) = delete;

    uint64_t insert(const std::string& url) {
        std::string escaped(url.size() * 2 + 1, '\0');
        ensure();
        escaped.resize(mysql_real_escape_string(db_, escaped.data(), url.data(), url.size()));
        query("INSERT INTO urls (long_url) VALUES ('" + escaped + "')");
        return mysql_insert_id(db_);
    }

    std::optional<std::string> find(uint64_t id) {
        ensure();
        query("SELECT long_url FROM urls WHERE id = " + std::to_string(id));
        MYSQL_RES* res = mysql_store_result(db_);
        if (!res) fail();
        std::optional<std::string> out;
        if (MYSQL_ROW row = mysql_fetch_row(res)) out = row[0];
        mysql_free_result(res);
        return out;
    }

private:
    void connect() {
        db_ = mysql_init(nullptr);
        if (!mysql_real_connect(db_, env("MYSQL_HOST", "127.0.0.1").c_str(),
                                env("MYSQL_USER", "root").c_str(),
                                env("MYSQL_PASSWORD", "").c_str(),
                                env("MYSQL_DATABASE", "shortener").c_str(),
                                std::stoi(env("MYSQL_PORT", "3306")), nullptr, 0))
            fail();
    }
    void ensure() { if (!db_) connect(); }
    void close() {
        if (db_) mysql_close(db_);
        db_ = nullptr;
    }
    void query(const std::string& sql) {
        if (mysql_real_query(db_, sql.data(), sql.size()) != 0) fail();
    }
    // Drops the connection so the next call reconnects.
    [[noreturn]] void fail() {
        std::string err = mysql_error(db_);
        close();
        throw std::runtime_error("mysql: " + err);
    }

    MYSQL* db_ = nullptr;
};
