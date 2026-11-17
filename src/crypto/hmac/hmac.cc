#include "sdk/crypto/hmac/hmac.h"

#include <cstring>


namespace sdk::crypto::hmac
{


void hmac_sha3_ctx_init(hmac_sha3_set set, hmac_sha3_ctx *ctx, const uint8_t *k, size_t klen) noexcept {
  switch (set) {
    case hmac_sha3_set::hmac_sha3_224: {
      return;
    }
    case hmac_sha3_set::hmac_sha3_256: {
      ctx->hash_len_ = hash256_len;
      ctx->set_ = sha::sha3_set::sha3_256;
      sha::keccak_ctx_init(sha::sha3_set::sha3_256, &ctx->keccak_ctx_);
      break;
    }
    case hmac_sha3_set::hmac_sha3_512: {
      ctx->hash_len_ = hash512_len;
      ctx->set_ = sha::sha3_set::sha3_512;
      sha::keccak_ctx_init(sha::sha3_set::sha3_512, &ctx->keccak_ctx_);
      break;
    }
    default: return;
  }
  ::memset(ctx->ipad_, 0x36, ctx->keccak_ctx_.r_);
  ::memset(ctx->opad_, 0x5c, ctx->keccak_ctx_.r_);
  uint8_t key_hash[max_hash_len];
  if (klen > ctx->keccak_ctx_.r_) {
    sha::sha3(ctx->set_, key_hash, k, klen);
    k = key_hash;
    klen = ctx->hash_len_;
  }
  for (size_t i = 0; i < klen; ++i) {
    ctx->ipad_[i] ^= k[i];
    ctx->opad_[i] ^= k[i];
  }
  hmac_sha3_absorb(ctx, ctx->ipad_, ctx->keccak_ctx_.r_);
}

void hmac_sha3_absorb(hmac_sha3_ctx *ctx, const uint8_t *in, size_t inlen) noexcept {
  sha::keccak_absorb(&ctx->keccak_ctx_, in, inlen);
}

void hmac_sha3_finish(hmac_sha3_ctx *ctx, uint8_t *out) noexcept {
  uint8_t dgst[max_hash_len];
  sha::keccak_finalize(&ctx->keccak_ctx_);
  sha::keccak_squeeze(&ctx->keccak_ctx_, dgst, ctx->hash_len_);
  uint8_t buf[hmac_sha3_pad_len+max_hash_len];
  ::memcpy(buf, ctx->opad_, ctx->keccak_ctx_.r_);
  ::memcpy(buf+ctx->keccak_ctx_.r_, dgst, ctx->hash_len_);
  sha::sha3(ctx->set_, out, buf, ctx->keccak_ctx_.r_+ctx->hash_len_);
}

void hmac_sha3(
  hmac_sha3_set set, hmac_sha3_ctx *ctx,
  const uint8_t *k, size_t klen, const uint8_t *in, size_t inlen, uint8_t *out
) noexcept {
  hmac_sha3_ctx_init(set, ctx, k, klen);
  hmac_sha3_absorb(ctx, in, inlen);
  hmac_sha3_finish(ctx, out);
}


} // namespace sdk::crypto::hmac