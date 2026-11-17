#include "sdk/crypto/mode/cbc.h"

#include "sdk/crypto/aes/aes.h"


namespace sdk::crypto::mode
{


bool cbc_aes_encrypt(cbc_aes_set set, 
  const uint8_t *key, const uint8_t *in, uint8_t *out, size_t len, uint8_t *iv
) noexcept {
  if (!key || !in || !out || !iv) return false;
  aes::aes_set aes_set;
  switch (set) {
    case cbc_aes_set::cbc_aes128: aes_set = aes::aes_set::aes128; break;
    case cbc_aes_set::cbc_aes192: aes_set = aes::aes_set::aes192; break;
    case cbc_aes_set::cbc_aes256: aes_set = aes::aes_set::aes256; break;
    default: return false;
  }
  uint8_t block[aes::aes_block_len];
  for (size_t i = 0; i < len; i += aes::aes_block_len) {
    for (size_t j = 0; j < aes::aes_block_len; ++j) block[j] = in[i+j] ^ iv[j];
    if (!aes::encrypt(aes_set, key, block, out+i)) return false;
    for (size_t j = 0; j < aes::aes_block_len; ++j) iv[j] = out[i+j];
  }
  return true;
}


bool cbc_aes_decrypt(cbc_aes_set set, 
  const uint8_t *key, const uint8_t *in, uint8_t *out, size_t len, uint8_t *iv
) noexcept {
  if (!key || !in || !out || !iv) return false;
  aes::aes_set aes_set;
  switch (set) {
    case cbc_aes_set::cbc_aes128: aes_set = aes::aes_set::aes128; break;
    case cbc_aes_set::cbc_aes192: aes_set = aes::aes_set::aes192; break;
    case cbc_aes_set::cbc_aes256: aes_set = aes::aes_set::aes256; break;
    default: return false;
  }
  uint8_t block[aes::aes_block_len], temp[aes::aes_block_len];
  for (size_t i = 0; i < len; i += aes::aes_block_len) {
    for (size_t j = 0; j < aes::aes_block_len; ++j) temp[j] = in[i+j];
    if (!aes::decrypt(aes_set, key, in+i, block)) return false;
    for (size_t j = 0; j < aes::aes_block_len; ++j) out[i+j] = block[j] ^ iv[j];
    for (size_t j = 0; j < aes::aes_block_len; ++j) iv[j] = temp[j];
  }
  return true;
}


} // namespace sdk::crypto::mode