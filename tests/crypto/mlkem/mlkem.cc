#include "sdk/crypto/mlkem/mlkem.h"
#include "sdk/crypto/sha/sha3.h"
#include "../check.h"
#include <array>
#include <algorithm>

int main() {
  using namespace sdk::crypto::mlkem;
  struct parameters { mlkem_set set; size_t ek, dk, cipher; };
  // Ciphertext sizes are the public ML-KEM wire sizes, not internal context fields.
  const parameters sets[] = {
    {mlkem_set::mlkem_512, mlkem512_ek_len, mlkem512_dk_len, 768},
    {mlkem_set::mlkem_768, mlkem768_ek_len, mlkem768_dk_len, 1088},
    {mlkem_set::mlkem_1024, mlkem1024_ek_len, mlkem1024_dk_len, 1568},
  };
  for (const auto &p : sets) {
    std::vector<uint8_t> ek(p.ek), dk(p.dk), cipher(p.cipher);
    std::array<uint8_t, mlkem_msg_len> alice{}, bob{}, rejected{};
    CHECK(mlkem_key_gen(p.set, ek.data(), dk.data()));
    for (unsigned round = 0; round < 3; ++round) {
      CHECK(mlkem_encap(p.set, cipher.data(), alice.data(), ek.data()));
      const auto saved_cipher = cipher, saved_dk = dk;
      CHECK(mlkem_decap(p.set, bob.data(), cipher.data(), dk.data()));
      CHECK(alice == bob);
      CHECK(cipher == saved_cipher && dk == saved_dk);
      cipher[0] ^= 1;
      CHECK(mlkem_decap(p.set, rejected.data(), cipher.data(), dk.data()));
      CHECK(rejected != alice);
      // Implicit rejection returns SHAKE256(z || modified ciphertext), not failure.
      std::vector<uint8_t> rejection_input(dk.end()-seed_len, dk.end());
      rejection_input.insert(rejection_input.end(), cipher.begin(), cipher.end());
      CHECK(sdk::crypto::sha::shake(sdk::crypto::sha::shake_set::shake256,
        bob.data(), bob.size(), rejection_input.data(), rejection_input.size()));
      CHECK(rejected == bob);
    }
    CHECK(!mlkem_key_gen(p.set, nullptr, dk.data()));
    CHECK(!mlkem_key_gen(p.set, ek.data(), nullptr));
    for (unsigned mask = 1; mask < 8; ++mask) {
      CHECK(!mlkem_encap(p.set, mask & 1 ? nullptr : cipher.data(),
        mask & 2 ? nullptr : alice.data(), mask & 4 ? nullptr : ek.data()));
      CHECK(!mlkem_decap(p.set, mask & 1 ? nullptr : bob.data(),
        mask & 2 ? nullptr : cipher.data(), mask & 4 ? nullptr : dk.data()));
    }
    const auto old_ek = ek, old_dk = dk, old_cipher = cipher;
    const auto old_alice = alice, old_bob = bob;
    const auto invalid = static_cast<mlkem_set>(99);
    CHECK(!mlkem_key_gen(invalid, ek.data(), dk.data()));
    CHECK(!mlkem_encap(invalid, cipher.data(), alice.data(), ek.data()));
    CHECK(!mlkem_decap(invalid, bob.data(), cipher.data(), dk.data()));
    CHECK(ek == old_ek && dk == old_dk && cipher == old_cipher);
    CHECK(alice == old_alice && bob == old_bob);
  }
}
