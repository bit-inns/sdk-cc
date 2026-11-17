#ifndef SDK_CRYPTO_MLKEM_MLKEM_H
#define SDK_CRYPTO_MLKEM_MLKEM_H

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

#include "sdk/crypto/ctops.h"
#include "sdk/crypto/macro.h"
#include "sdk/crypto/mlkem/ntt.h"
#include "sdk/crypto/mlkem/poly.h"
#include "sdk/crypto/mlkem/shake.h"
#include "sdk/crypto/rand.h"
#include "sdk/crypto/sha/sha3.h"


namespace sdk::crypto::mlkem
{


  namespace impl
  {


  struct mlkem_ctx
  {
    unsigned int k_;
    unsigned int eta1_;
    unsigned int compressed_poly_len_;
    unsigned int poly_vec_len_;
    unsigned int compressed_poly_vec_len_;
    unsigned int ek_len_;
    unsigned int dk_len_;
  };


  } // namespace impl


/**
 * Key generation scheme, specified as algo 16 and 19
 * @param ek: output encapsulation key
 * @param dk: output decapsulation key */
bool mlkem_key_gen(mlkem_set set, uint8_t *ek, uint8_t *dk) noexcept;

/**
 * Encapsulate, specified as algo 17 and 20
 * @param cipher: cipher text
 * @param sk: the shared secret key used for future symmetric encryption
 * @param ek: the encryption key received */
bool mlkem_encap(mlkem_set set, uint8_t *cipher, uint8_t *sk, const uint8_t *ek) noexcept;

/**
 * Decapsulation, specified as algo 18 and 21
 * @param ss: output shared secret key
 */
bool mlkem_decap(mlkem_set set, uint8_t *ss, uint8_t *cipher, uint8_t *dk) noexcept;


} // namespace sdk::crypto::mlkem


#endif // #ifndef SDK_CRYPTO_MLKEM_MLKEM_H