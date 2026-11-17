#ifndef SDK_CRYPTO_AES_AES_H
#define SDK_CRYPTO_AES_AES_H

#include <cstdint>

#include "sdk/crypto/macro.h"


namespace sdk::crypto::aes
{


  namespace impl
  {


  struct aes_ctx
  {
    uint8_t round_keys_[impl::aes_max_rounds+1][impl::aes_round_key_len];
    unsigned int nr_;
    unsigned int kl_;
    uint64_t state_[aes_block_len/sizeof(uint64_t)];
    static_assert(aes_block_len/sizeof(uint64_t)==2, "sdk::crypto : aes error");
  };


  } // namespace impl


/** 
 * Encrypt one 16-byte block; in-place operation is supported.
 */
bool encrypt(aes_set set, const uint8_t *key, const uint8_t *in, uint8_t *out) noexcept;

/** 
 * Decrypt one 16-byte block; in-place operation is supported.
 */
bool decrypt(aes_set set, const uint8_t *key, const uint8_t *in, uint8_t *out) noexcept;


} // namespace sdk::crypto::aes


#endif // #ifndef SDK_CRYPTO_AES_AES_H