#pragma once
#include <string_view>

// Accepts only http(s) URLs without whitespace or control characters.
inline bool is_valid_url(std::string_view url) {
    if (url.size() > 2048) return false;
    std::size_t host = 0;
    if (url.rfind("http://", 0) == 0) host = 7;
    else if (url.rfind("https://", 0) == 0) host = 8;
    else return false;
    if (url.size() <= host || url[host] == '/') return false;
    for (unsigned char c : url)
        if (c <= 0x20 || c == 0x7f) return false;
    return true;
}
