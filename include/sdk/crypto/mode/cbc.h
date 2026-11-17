#ifndef SDK_CRYPTO_MODE_CBC_H
#define SDK_CRYPTO_MODE_CBC_H

#include <cstddef>
#include <cstdint>

#include "sdk/crypto/macro.h"


namespace sdk::crypto::mode
{


bool cbc_aes_encrypt(cbc_aes_set set, 
  const uint8_t *key, const uint8_t *in, uint8_t *out, size_t len, uint8_t *iv
) noexcept;

bool cbc_aes_decrypt(cbc_aes_set set, 
  const uint8_t *key, const uint8_t *in, uint8_t *out, size_t len, uint8_t *iv
) noexcept;


} // namespace sdk::crypto::mode


#endif // #ifndef SDK_CRYPTO_MODE_CBC_H