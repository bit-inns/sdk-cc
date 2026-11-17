#include "sdk/crypto/aes/aes.h"
#include "../check.h"
#include <algorithm>

int main() {
  using namespace sdk::crypto::aes;
  const auto plain = hex_bytes("00112233445566778899aabbccddeeff");
  {
    const auto key = hex_bytes("000102030405060708090a0b0c0d0e0f");
    const auto cipher = hex_bytes("69c4e0d86a7b0430d8cdb78070b4c55a");
    std::vector<uint8_t> out(18);
    CHECK(encrypt(aes_set::aes128, key.data(), plain.data(), out.data()+1));
    CHECK(std::equal(cipher.begin(), cipher.end(), out.begin()+1));
    CHECK(decrypt(aes_set::aes128, key.data(), out.data()+1, out.data()+1));
    CHECK(std::equal(plain.begin(), plain.end(), out.begin()+1));
    CHECK(encrypt(aes_set::aes128, key.data(), out.data()+1, out.data()+1));
    CHECK(std::equal(cipher.begin(), cipher.end(), out.begin()+1));
    CHECK(out.front() == 0 && out.back() == 0);
    for (auto fn : {encrypt, decrypt}) {
      for (unsigned mask = 1; mask < 8; ++mask) {
        const auto before = out;
        CHECK(!fn(aes_set::aes128, mask & 1 ? nullptr : key.data(),
          mask & 2 ? nullptr : plain.data(), mask & 4 ? nullptr : out.data()+1));
        CHECK(out == before);
      }
      const auto before = out;
      CHECK(!fn(static_cast<aes_set>(99), key.data(), plain.data(), out.data()+1));
      CHECK(out == before);
    }
  }
  {
    const auto key = hex_bytes("000102030405060708090a0b0c0d0e0f1011121314151617");
    const auto cipher = hex_bytes("dda97ca4864cdfe06eaf70a0ec0d7191");
    std::vector<uint8_t> out(18);
    CHECK(encrypt(aes_set::aes192, key.data(), plain.data(), out.data()+1));
    CHECK(std::equal(cipher.begin(), cipher.end(), out.begin()+1));
    CHECK(decrypt(aes_set::aes192, key.data(), out.data()+1, out.data()+1));
    CHECK(std::equal(plain.begin(), plain.end(), out.begin()+1));
    CHECK(encrypt(aes_set::aes192, key.data(), out.data()+1, out.data()+1));
    CHECK(std::equal(cipher.begin(), cipher.end(), out.begin()+1));
    CHECK(out.front() == 0 && out.back() == 0);
    for (auto fn : {encrypt, decrypt}) {
      for (unsigned mask = 1; mask < 8; ++mask) {
        const auto before = out;
        CHECK(!fn(aes_set::aes192, mask & 1 ? nullptr : key.data(),
          mask & 2 ? nullptr : plain.data(), mask & 4 ? nullptr : out.data()+1));
        CHECK(out == before);
      }
      const auto before = out;
      CHECK(!fn(static_cast<aes_set>(99), key.data(), plain.data(), out.data()+1));
      CHECK(out == before);
    }
  }
  {
    const auto key = hex_bytes("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f");
    const auto cipher = hex_bytes("8ea2b7ca516745bfeafc49904b496089");
    std::vector<uint8_t> out(18);
    CHECK(encrypt(aes_set::aes256, key.data(), plain.data(), out.data()+1));
    CHECK(std::equal(cipher.begin(), cipher.end(), out.begin()+1));
    CHECK(decrypt(aes_set::aes256, key.data(), out.data()+1, out.data()+1));
    CHECK(std::equal(plain.begin(), plain.end(), out.begin()+1));
    CHECK(encrypt(aes_set::aes256, key.data(), out.data()+1, out.data()+1));
    CHECK(std::equal(cipher.begin(), cipher.end(), out.begin()+1));
    CHECK(out.front() == 0 && out.back() == 0);
    for (auto fn : {encrypt, decrypt}) {
      for (unsigned mask = 1; mask < 8; ++mask) {
        const auto before = out;
        CHECK(!fn(aes_set::aes256, mask & 1 ? nullptr : key.data(),
          mask & 2 ? nullptr : plain.data(), mask & 4 ? nullptr : out.data()+1));
        CHECK(out == before);
      }
      const auto before = out;
      CHECK(!fn(static_cast<aes_set>(99), key.data(), plain.data(), out.data()+1));
      CHECK(out == before);
    }
  }
}
