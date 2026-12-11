#pragma once
#include <algorithm>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace base62 {

inline constexpr std::string_view kAlphabet =
    "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

inline std::string encode(uint64_t n) {
    std::string out;
    do {
        out.push_back(kAlphabet[n % 62]);
        n /= 62;
    } while (n > 0);
    std::reverse(out.begin(), out.end());
    return out;
}

inline std::optional<uint64_t> decode(std::string_view s) {
    if (s.empty() || s.size() > 10) return std::nullopt;  // 62^10 fits in 64 bits
    uint64_t n = 0;
    for (char c : s) {
        auto pos = kAlphabet.find(c);
        if (pos == std::string_view::npos) return std::nullopt;
        n = n * 62 + pos;
    }
    return n;
}

}  // namespace base62
