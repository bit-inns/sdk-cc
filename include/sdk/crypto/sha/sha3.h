#ifndef SDK_CRYPTO_SHA_SHA3_H
#define SDK_CRYPTO_SHA_SHA3_H

#include <cstddef>

#include "sdk/crypto/macro.h"


namespace sdk::crypto::sha
{


struct keccak_ctx 
{
  uint64_t s_[25];
  unsigned int p_;
  unsigned int r_;
  uint8_t suffix_;
};

/**
 * Initialize sha3 context.
 * @note !!SHA3-224 currently not supported
 */
void keccak_ctx_init(sha3_set set, keccak_ctx *ctx) noexcept;
/**
 * Initialize sha3 context.
 */
void keccak_ctx_init(shake_set set, keccak_ctx *ctx) noexcept;

/**
 * Absorb an input chunk without adding padding.
 * @note Initialize ctx before the first chunk. Finalize once after the last chunk;
 * do not absorb more input after finalization or squeezing.
 * @note in must contain at least inlen readable bytes for the duration of this call.
 */
void keccak_absorb(keccak_ctx *ctx, const uint8_t *in, size_t inlen) noexcept;

/**
 * Add padding and prepare the state for squeezing.
 * @note Call exactly once after streaming absorption. Do not call after
 * keccak_absorb_at_once, which already adds padding.
 */
void keccak_finalize(keccak_ctx *ctx) noexcept;

/**
 * Squeeze outlen bytes and advance the output position.
 * @param out destination buffer with space for outlen bytes.
 * @param outlen number of output bytes.
 * @note Call after keccak_finalize or keccak_absorb_at_once. Repeated calls
 * continue the output stream, including across block boundaries.
 * @note For SHA3, limit total output to the selected digest size. SHAKE supports
 * arbitrary output lengths. Do not absorb more input without reinitializing ctx.
 * @note out must remain valid for the duration of this call.
 */
void keccak_squeeze(keccak_ctx *ctx, uint8_t *out, size_t outlen) noexcept;

/**
 * Clear the state, absorb a complete message, and add padding.
 * @note Initialize ctx to configure its rate and suffix first. This discards any
 * previous message; squeeze output directly afterward without calling finalize.
 * @note ctx must be non-null, and in must contain at least inlen readable bytes
 * for the duration of this call.
 */
void keccak_absorb_at_once(keccak_ctx *ctx, const uint8_t *in, size_t inlen) noexcept;

/**
 * Squeeze nblocks complete rate-sized blocks.
 * @note ctx must be non-null and positioned at a block boundary after finalization,
 * one-shot absorption, or a previous complete-block squeeze. Do not call after a
 * partial-block squeeze; this function does not update ctx->p_.
 * @note out must have space for nblocks * ctx->r_ bytes for the duration of this call.
 */
void keccak_squeeze_blocks(keccak_ctx *ctx, uint8_t *out, size_t nblocks) noexcept;


/**
 * Compute the requested number of SHAKE output bytes.
 * @param out destination buffer with space for the requested output.
 * @param outlen number of output bytes.
 * @param in input buffer containing at least inlen readable bytes.
 * @param inlen number of input bytes.
 * @note Use a valid set. Buffers must remain valid for the duration of this call.
 */
void shake(shake_set set, uint8_t *out, size_t outlen, const uint8_t *in, size_t inlen) noexcept;


/**
 * Compute a SHA3 digest.
 * @param out destination buffer with space for the requested output.
 * @param in input buffer containing at least inlen readable bytes.
 * @param inlen number of input bytes.
 * @note The current implementation supports SHA3-256 and SHA3-512; SHA3-224
 * returns without writing a digest. Buffers must remain valid during this call.
 */
void sha3(sha3_set set, uint8_t *out, const uint8_t *in, size_t inlen) noexcept;


} // namespace sdk::crypto::sha


#endif // #ifndef SDK_CRYPTO_SHA_SHA3_H
