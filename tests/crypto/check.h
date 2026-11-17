#ifndef SDK_TESTS_CRYPTO_CHECK_H
#define SDK_TESTS_CRYPTO_CHECK_H

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <string_view>
#include <vector>

// Keep checks enabled in Release builds and report the failing expression.
#define CHECK(expr) do { if (!(expr)) { \
  std::fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #expr); \
  std::abort(); \
} } while (false)

inline std::vector<uint8_t> hex_bytes(std::string_view text) {
  CHECK(text.size() % 2 == 0);
  auto digit = [](char c) -> unsigned {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    CHECK(false);
    return 0;
  };
  std::vector<uint8_t> result;
  for (size_t i = 0; i < text.size(); i += 2)
    result.push_back((digit(text[i]) << 4) | digit(text[i+1]));
  return result;
}

#endif