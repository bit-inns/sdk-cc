#include "sdk/crypto/mode/cbc.h"
#include "../check.h"
#include <algorithm>
#include <array>

int main() {
  using namespace sdk::crypto::mode;
  // AES-128 CBC known-answer example, four blocks.
  const uint8_t key[16] = {
    0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
    0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
  };
  const std::array<uint8_t, 16> initial_iv = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
  };
  const std::array<uint8_t, 64> plain = {
    0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40, 0x9f, 0x96, 0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a,
    0xae, 0x2d, 0x8a, 0x57, 0x1e, 0x03, 0xac, 0x9c, 0x9e, 0xb7, 0x6f, 0xac, 0x45, 0xaf, 0x8e, 0x51,
    0x30, 0xc8, 0x1c, 0x46, 0xa3, 0x5c, 0xe4, 0x11, 0xe5, 0xfb, 0xc1, 0x19, 0x1a, 0x0a, 0x52, 0xef,
    0xf6, 0x9f, 0x24, 0x45, 0xdf, 0x4f, 0x9b, 0x17, 0xad, 0x2b, 0x41, 0x7b, 0xe6, 0x6c, 0x37, 0x10
  };
  const std::array<uint8_t, 64> expected = {
    0x76, 0x49, 0xab, 0xac, 0x81, 0x19, 0xb2, 0x46, 0xce, 0xe9, 0x8e, 0x9b, 0x12, 0xe9, 0x19, 0x7d,
    0x50, 0x86, 0xcb, 0x9b, 0x50, 0x72, 0x19, 0xee, 0x95, 0xdb, 0x11, 0x3a, 0x91, 0x76, 0x78, 0xb2,
    0x73, 0xbe, 0xd6, 0xb8, 0xe3, 0xc1, 0x74, 0x3b, 0x71, 0x16, 0xe6, 0x9e, 0x22, 0x22, 0x95, 0x16,
    0x3f, 0xf1, 0xca, 0xa1, 0x68, 0x1f, 0xac, 0x09, 0x12, 0x0e, 0xca, 0x30, 0x75, 0x86, 0xe1, 0xa7
  };

  for (auto fn : {cbc_aes_encrypt, cbc_aes_decrypt}) {
    const bool encrypt = fn == cbc_aes_encrypt;
    const auto &input = encrypt ? plain : expected;
    const auto &answer = encrypt ? expected : plain;
    auto iv = initial_iv;
    std::array<uint8_t, 64> out{};
    CHECK(fn(cbc_aes_set::cbc_aes128, key, input.data(), out.data(), out.size(), iv.data()));
    CHECK(out == answer);
    CHECK(std::equal(iv.begin(), iv.end(), expected.end()-16));
    out = input;
    iv = initial_iv;
    CHECK(fn(cbc_aes_set::cbc_aes128, key, out.data(), out.data(), 16, iv.data()));
    CHECK(fn(cbc_aes_set::cbc_aes128, key, out.data()+16, out.data()+16, 48, iv.data()));
    CHECK(out == answer);
    CHECK(std::equal(iv.begin(), iv.end(), expected.end()-16));
    for (unsigned mask = 1; mask < 16; ++mask) {
      out = input; iv = initial_iv;
      CHECK(!fn(cbc_aes_set::cbc_aes128, mask & 1 ? nullptr : key,
        mask & 2 ? nullptr : input.data(), mask & 4 ? nullptr : out.data(), 16,
        mask & 8 ? nullptr : iv.data()));
      CHECK(out == input && iv == initial_iv);
    }
    CHECK(!fn(static_cast<cbc_aes_set>(99), key, input.data(), out.data(), 16, iv.data()));
    CHECK(out == input && iv == initial_iv);
    CHECK(fn(cbc_aes_set::cbc_aes128, key, input.data(), out.data(), 0, iv.data()));
    CHECK(out == input && iv == initial_iv);
  }
  {
    const auto key = hex_bytes("8e73b0f7da0e6452c810f32b809079e562f8ead2522c6b7b");
    const auto expected = hex_bytes("4f021db243bc633d7178183a9fa071e8");
    auto iv = initial_iv;
    std::vector<uint8_t> out(16);
    CHECK(cbc_aes_encrypt(cbc_aes_set::cbc_aes192, key.data(), plain.data(), out.data(), 16, iv.data()));
    CHECK(out == expected);
    iv = initial_iv;
    CHECK(cbc_aes_decrypt(cbc_aes_set::cbc_aes192, key.data(), out.data(), out.data(), 16, iv.data()));
    CHECK(std::equal(out.begin(), out.end(), plain.begin()));
  }
  {
    const auto key = hex_bytes("603deb1015ca71be2b73aef0857d77811f352c073b6108d72d9810a30914dff4");
    const auto expected = hex_bytes("f58c4c04d6e5f1ba779eabfb5f7bfbd6");
    auto iv = initial_iv;
    std::vector<uint8_t> out(16);
    CHECK(cbc_aes_encrypt(cbc_aes_set::cbc_aes256, key.data(), plain.data(), out.data(), 16, iv.data()));
    CHECK(out == expected);
    iv = initial_iv;
    CHECK(cbc_aes_decrypt(cbc_aes_set::cbc_aes256, key.data(), out.data(), out.data(), 16, iv.data()));
    CHECK(std::equal(out.begin(), out.end(), plain.begin()));
  }
}
