#include <gtest/gtest.h>

#include "base62.hpp"
#include "url.hpp"

TEST(Base62, RoundTrip) {
    for (uint64_t n : {0ULL, 1ULL, 61ULL, 62ULL, 5000000ULL, 1ULL << 50})
        EXPECT_EQ(base62::decode(base62::encode(n)), n);
}

TEST(Base62, RejectsBadInput) {
    EXPECT_FALSE(base62::decode(""));
    EXPECT_FALSE(base62::decode("a-b"));
    EXPECT_FALSE(base62::decode("zzzzzzzzzzz"));
}

TEST(Url, Validation) {
    EXPECT_TRUE(is_valid_url("https://example.com/a?b=1"));
    EXPECT_FALSE(is_valid_url("ftp://example.com"));
    EXPECT_FALSE(is_valid_url("http://"));
    EXPECT_FALSE(is_valid_url("http://a.com/\r\nSet-Cookie: x"));
}
