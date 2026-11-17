#ifndef SDK_CRYPTO_HMAC_H
#define SDK_CRYPTO_HMAC_H

#include <cstddef>

#include "sdk/crypto/macro.h"
#include "sdk/crypto/sha/sha3.h"


namespace sdk::crypto::hmac
{


struct hmac_sha3_ctx
{
  unsigned int hash_len_;
  sha::sha3_set set_;

  sha::keccak_ctx keccak_ctx_;
  uint8_t ipad_[hmac_sha3_pad_len];
  uint8_t opad_[hmac_sha3_pad_len];
};


/**
 * Init the hmac sha3 context, xor the key and ipad/opad.
 * @note !!SHA3-224 currently not supported.
 */
void hmac_sha3_ctx_init(hmac_sha3_set set, hmac_sha3_ctx *ctx, const uint8_t *k, size_t klen) noexcept;

/**
 * Absorb the data into the context to permute.
 * @param set a sha3 set
 * @param ctx the sha3 ctx created before
 * @note !!SHA3-224 is not currently supported.
 */
void hmac_sha3_absorb(hmac_sha3_ctx *ctx, const uint8_t *in, size_t inlen) noexcept;

/**
 * Write the hash into out.
 */
void hmac_sha3_finish(hmac_sha3_ctx *ctx, uint8_t *out) noexcept;

/**
 * Digest the data at once.
 * @note !!SHA3-224 currently not supported.
 * @note !!Be cautious about file and memory size.
 */
void hmac_sha3(
  hmac_sha3_set set, hmac_sha3_ctx *ctx,
  const uint8_t *k, size_t klen, const uint8_t *in, size_t inlen, uint8_t *out
) noexcept;



} // namespace sdk::crypto::hmac


#endif // #ifndef SDK_CRYPTO_HMAC_H