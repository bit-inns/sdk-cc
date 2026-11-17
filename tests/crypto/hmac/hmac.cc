#include "sdk/crypto/hmac/hmac.h"
#include "../check.h"

int main() {
  using namespace sdk::crypto::hmac;
  {
    const auto key = hex_bytes("6b6579"), input = hex_bytes("54686520717569636b2062726f776e20666f78206a756d7073206f76657220746865206c617a7920646f67");
    const auto expected = hex_bytes("8c6e0683409427f8931711b10ca92a506eb1fafa48fadd66d76126f47ac2c333");
    std::vector<uint8_t> out(expected.size());
    hmac_sha3_ctx ctx{};
    CHECK(hmac_sha3(hmac_sha3_set::hmac_sha3_256, &ctx, key.data(), key.size(), input.data(), input.size(), out.data()));
    CHECK(out == expected);
    CHECK(hmac_sha3_ctx_init(hmac_sha3_set::hmac_sha3_256, &ctx, key.data(), key.size()));
    CHECK(hmac_sha3_absorb(&ctx, input.data(), 5));
    CHECK(hmac_sha3_absorb(&ctx, input.data()+5, input.size()-5));
    CHECK(hmac_sha3_finish(&ctx, out.data()));
    CHECK(out == expected);
  }
  {
    const auto key = hex_bytes("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7"), input = hex_bytes("54686520717569636b2062726f776e20666f78206a756d7073206f76657220746865206c617a7920646f67");
    const auto expected = hex_bytes("2a48cf931ce513d0b65f67fa1d1376d4d82901de5c39804f0b46bcb99182b53b");
    std::vector<uint8_t> out(expected.size());
    hmac_sha3_ctx ctx{};
    CHECK(hmac_sha3(hmac_sha3_set::hmac_sha3_256, &ctx, key.data(), key.size(), input.data(), input.size(), out.data()));
    CHECK(out == expected);
    CHECK(hmac_sha3_ctx_init(hmac_sha3_set::hmac_sha3_256, &ctx, key.data(), key.size()));
    CHECK(hmac_sha3_absorb(&ctx, input.data(), 5));
    CHECK(hmac_sha3_absorb(&ctx, input.data()+5, input.size()-5));
    CHECK(hmac_sha3_finish(&ctx, out.data()));
    CHECK(out == expected);
  }
  {
    const auto key = hex_bytes("6b6579"), input = hex_bytes("54686520717569636b2062726f776e20666f78206a756d7073206f76657220746865206c617a7920646f67");
    const auto expected = hex_bytes("237a35049c40b3ef5ddd960b3dc893d8284953b9a4756611b1b61bffcf53edd979f93547db714b06ef0a692062c609b70208ab8d4a280ceee40ed8100f293063");
    std::vector<uint8_t> out(expected.size());
    hmac_sha3_ctx ctx{};
    CHECK(hmac_sha3(hmac_sha3_set::hmac_sha3_512, &ctx, key.data(), key.size(), input.data(), input.size(), out.data()));
    CHECK(out == expected);
    CHECK(hmac_sha3_ctx_init(hmac_sha3_set::hmac_sha3_512, &ctx, key.data(), key.size()));
    CHECK(hmac_sha3_absorb(&ctx, input.data(), 5));
    CHECK(hmac_sha3_absorb(&ctx, input.data()+5, input.size()-5));
    CHECK(hmac_sha3_finish(&ctx, out.data()));
    CHECK(out == expected);
  }
  {
    const auto key = hex_bytes("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7"), input = hex_bytes("54686520717569636b2062726f776e20666f78206a756d7073206f76657220746865206c617a7920646f67");
    const auto expected = hex_bytes("a44498c88dbeb3267ec1e380f1bbedde06e99d5dded3719559b88c1d42ff2aa57d7f2155e654e8c448e7d3547399176bf458d309403d03ea5bcfeba7b531fdc0");
    std::vector<uint8_t> out(expected.size());
    hmac_sha3_ctx ctx{};
    CHECK(hmac_sha3(hmac_sha3_set::hmac_sha3_512, &ctx, key.data(), key.size(), input.data(), input.size(), out.data()));
    CHECK(out == expected);
    CHECK(hmac_sha3_ctx_init(hmac_sha3_set::hmac_sha3_512, &ctx, key.data(), key.size()));
    CHECK(hmac_sha3_absorb(&ctx, input.data(), 5));
    CHECK(hmac_sha3_absorb(&ctx, input.data()+5, input.size()-5));
    CHECK(hmac_sha3_finish(&ctx, out.data()));
    CHECK(out == expected);
  }
  uint8_t byte = 0;
  hmac_sha3_ctx ctx{};
  CHECK(!hmac_sha3_ctx_init(static_cast<hmac_sha3_set>(99), &ctx, &byte, 1));
  CHECK(!hmac_sha3_ctx_init(hmac_sha3_set::hmac_sha3_256, nullptr, &byte, 1));
  CHECK(!hmac_sha3_ctx_init(hmac_sha3_set::hmac_sha3_256, &ctx, nullptr, 1));
  CHECK(!hmac_sha3_absorb(nullptr, &byte, 1));
  CHECK(!hmac_sha3_absorb(&ctx, nullptr, 1));
  CHECK(!hmac_sha3_finish(nullptr, &byte));
  CHECK(!hmac_sha3_finish(&ctx, nullptr));
}
