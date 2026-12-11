#pragma once
#include <hiredis/hiredis.h>

#include <optional>
#include <string>

// Best-effort Redis cache: any failure is treated as a miss. One instance per thread.
class Cache {
public:
    Cache(std::string host, int port, bool enabled)
        : host_(std::move(host)), port_(port), enabled_(enabled) {}
    ~Cache() { close(); }
    Cache(const Cache&) = delete;
    Cache& operator=(const Cache&) = delete;

    std::optional<std::string> get(const std::string& code) {
        std::optional<std::string> out;
        if (!ensure()) return out;
        auto* r = static_cast<redisReply*>(redisCommand(ctx_, "GET url:%s", code.c_str()));
        if (!r) { close(); return out; }
        if (r->type == REDIS_REPLY_STRING) out = std::string(r->str, r->len);
        freeReplyObject(r);
        return out;
    }

    void put(const std::string& code, const std::string& url) {
        if (!ensure()) return;
        auto* r = static_cast<redisReply*>(
            redisCommand(ctx_, "SETEX url:%s 86400 %b", code.c_str(), url.data(), url.size()));
        if (!r) { close(); return; }
        freeReplyObject(r);
    }

private:
    bool ensure() {
        if (!enabled_) return false;
        if (!ctx_) {
            ctx_ = redisConnectWithTimeout(host_.c_str(), port_, timeval{0, 200000});
            if (ctx_ && ctx_->err) close();
            if (ctx_) redisSetTimeout(ctx_, timeval{0, 200000});
        }
        return ctx_ != nullptr;
    }
    void close() {
        if (ctx_) redisFree(ctx_);
        ctx_ = nullptr;
    }

    std::string host_;
    int port_;
    bool enabled_;
    redisContext* ctx_ = nullptr;
};
