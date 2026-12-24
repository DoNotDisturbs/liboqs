/*
 *  SPDX-License-Identifier: MIT
 */

/* AES-NI versions of the FAEST PRG (AES-CTR) and one-way function for the Round-2
 * reference implementation.
 *
 * The Round-2 reference code only has a byte-wise software AES. The key schedules and
 * the prg_aesni_* and owf_*_aesni functions below are the FAEST authors' own code, taken
 * unchanged from aesni.h, aes.c and owf.c of their Round-3 package (only the ROUNDS_*
 * names are adapted), so that both rounds use the same kind of AES. As in Round 3, the
 * EM-192 and EM-256 one-way functions (Rijndael with larger blocks) have no such version.
 * Included by aes.c, and by owf.c with FAEST_OQS_AESNI_OWF defined. */

#ifndef FAEST_OQS_AESNI_H
#define FAEST_OQS_AESNI_H

#include <stdint.h>
#include <string.h>

#include "macros.h"

#include <emmintrin.h>
#include <wmmintrin.h>

#if !defined(ATTR_TARGET_AESNI)
#define ATTR_TARGET_AESNI __attribute__((target("sse2,aes")))
#endif

ATTR_TARGET_AESNI static inline __m128i aes128_keyexpand(__m128i key) {
  key = _mm_xor_si128(key, _mm_slli_si128(key, 4));
  key = _mm_xor_si128(key, _mm_slli_si128(key, 4));
  return _mm_xor_si128(key, _mm_slli_si128(key, 4));
}

ATTR_TARGET_AESNI static inline __m128i aes192_keyexpand_2(__m128i key, __m128i key2) {
  key  = _mm_shuffle_epi32(key, 0xff);
  key2 = _mm_xor_si128(key2, _mm_slli_si128(key2, 4));
  return _mm_xor_si128(key, key2);
}

#define KEYEXP128_H(K1, K2, I, S)                                                                  \
  _mm_xor_si128(aes128_keyexpand(K1), _mm_shuffle_epi32(_mm_aeskeygenassist_si128(K2, I), S))

#define KEYEXP128(K, I) KEYEXP128_H(K, K, I, 0xff)
#define KEYEXP192(K1, K2, I) KEYEXP128_H(K1, K2, I, 0x55)
#define KEYEXP192_2(K1, K2) aes192_keyexpand_2(K1, K2)
#define KEYEXP256(K1, K2, I) KEYEXP128_H(K1, K2, I, 0xff)
#define KEYEXP256_2(K1, K2) KEYEXP128_H(K1, K2, 0x00, 0xaa)

ATTR_TARGET_AESNI static inline void aes128_expand_key_aesni(__m128i* rk, const uint8_t* key) {
  rk[0]  = _mm_loadu_si128((const __m128i_u*)key);
  rk[1]  = KEYEXP128(rk[0], 0x01);
  rk[2]  = KEYEXP128(rk[1], 0x02);
  rk[3]  = KEYEXP128(rk[2], 0x04);
  rk[4]  = KEYEXP128(rk[3], 0x08);
  rk[5]  = KEYEXP128(rk[4], 0x10);
  rk[6]  = KEYEXP128(rk[5], 0x20);
  rk[7]  = KEYEXP128(rk[6], 0x40);
  rk[8]  = KEYEXP128(rk[7], 0x80);
  rk[9]  = KEYEXP128(rk[8], 0x1B);
  rk[10] = KEYEXP128(rk[9], 0x36);
}

ATTR_TARGET_AESNI static inline void aes192_expand_key_aesni(__m128i* rk, const uint8_t* key) {
  __m128i temp[2];
  rk[0]   = _mm_loadu_si128((const __m128i_u*)key);
  rk[1]   = _mm_loadu_si64((const __m128i_u*)(key + 16));
  temp[0] = KEYEXP192(rk[0], rk[1], 0x01);
  temp[1] = KEYEXP192_2(temp[0], rk[1]);
  rk[1]   = _mm_castpd_si128(_mm_shuffle_pd(_mm_castsi128_pd(rk[1]), _mm_castsi128_pd(temp[0]), 0));
  rk[2] = _mm_castpd_si128(_mm_shuffle_pd(_mm_castsi128_pd(temp[0]), _mm_castsi128_pd(temp[1]), 1));
  rk[3] = KEYEXP192(temp[0], temp[1], 0x02);
  rk[4] = KEYEXP192_2(rk[3], temp[1]);
  temp[0] = KEYEXP192(rk[3], rk[4], 0x04);
  temp[1] = KEYEXP192_2(temp[0], rk[4]);
  rk[4]   = _mm_castpd_si128(_mm_shuffle_pd(_mm_castsi128_pd(rk[4]), _mm_castsi128_pd(temp[0]), 0));
  rk[5] = _mm_castpd_si128(_mm_shuffle_pd(_mm_castsi128_pd(temp[0]), _mm_castsi128_pd(temp[1]), 1));
  rk[6] = KEYEXP192(temp[0], temp[1], 0x08);
  rk[7] = KEYEXP192_2(rk[6], temp[1]);
  temp[0] = KEYEXP192(rk[6], rk[7], 0x10);
  temp[1] = KEYEXP192_2(temp[0], rk[7]);
  rk[7]   = _mm_castpd_si128(_mm_shuffle_pd(_mm_castsi128_pd(rk[7]), _mm_castsi128_pd(temp[0]), 0));
  rk[8] = _mm_castpd_si128(_mm_shuffle_pd(_mm_castsi128_pd(temp[0]), _mm_castsi128_pd(temp[1]), 1));
  rk[9] = KEYEXP192(temp[0], temp[1], 0x20);
  rk[10]  = KEYEXP192_2(rk[9], temp[1]);
  temp[0] = KEYEXP192(rk[9], rk[10], 0x40);
  temp[1] = KEYEXP192_2(temp[0], rk[10]);
  rk[10] = _mm_castpd_si128(_mm_shuffle_pd(_mm_castsi128_pd(rk[10]), _mm_castsi128_pd(temp[0]), 0));
  rk[11] =
      _mm_castpd_si128(_mm_shuffle_pd(_mm_castsi128_pd(temp[0]), _mm_castsi128_pd(temp[1]), 1));
  rk[12] = KEYEXP192(temp[0], temp[1], 0x80);
}

ATTR_TARGET_AESNI static inline void aes256_expand_key_aesni(__m128i* rk, const uint8_t* key) {
  rk[0]  = _mm_loadu_si128((const __m128i_u*)key);
  rk[1]  = _mm_loadu_si128((const __m128i_u*)(key + 16));
  rk[2]  = KEYEXP256(rk[0], rk[1], 0x01);
  rk[3]  = KEYEXP256_2(rk[1], rk[2]);
  rk[4]  = KEYEXP256(rk[2], rk[3], 0x02);
  rk[5]  = KEYEXP256_2(rk[3], rk[4]);
  rk[6]  = KEYEXP256(rk[4], rk[5], 0x04);
  rk[7]  = KEYEXP256_2(rk[5], rk[6]);
  rk[8]  = KEYEXP256(rk[6], rk[7], 0x08);
  rk[9]  = KEYEXP256_2(rk[7], rk[8]);
  rk[10] = KEYEXP256(rk[8], rk[9], 0x10);
  rk[11] = KEYEXP256_2(rk[9], rk[10]);
  rk[12] = KEYEXP256(rk[10], rk[11], 0x20);
  rk[13] = KEYEXP256_2(rk[11], rk[12]);
  rk[14] = KEYEXP256(rk[12], rk[13], 0x40);
}

#if defined(FAEST_OQS_AESNI_OWF)

/* aes.c defines these itself */
#define ROUNDS_128 10
#define ROUNDS_192 12
#define ROUNDS_256 14

ATTR_TARGET_AESNI static void owf_128_aesni(const uint8_t* key, const uint8_t* input,
                                            uint8_t* output) {
  __m128i rk[ROUNDS_128 + 1];
  aes128_expand_key_aesni(rk, key);

  __m128i m = _mm_xor_si128(_mm_loadu_si128((const __m128i_u*)input), rk[0]);
  for (unsigned int round = 1; round != ROUNDS_128; ++round) {
    m = _mm_aesenc_si128(m, rk[round]);
  }
  m = _mm_aesenclast_si128(m, rk[ROUNDS_128]);
  _mm_storeu_si128((__m128i_u*)output, m);
}

ATTR_TARGET_AESNI static void owf_192_aesni(const uint8_t* key, const uint8_t* input,
                                            uint8_t* output) {
  __m128i rk[ROUNDS_192 + 1];
  aes192_expand_key_aesni(rk, key);

  __m128i temp[2];
  temp[1] = _mm_loadu_si128((const __m128i_u*)input);
  temp[0] = _mm_xor_si128(temp[1], rk[0]);
  temp[1] = _mm_xor_si128(temp[0], _mm_setr_epi32(1, 0, 0, 0));
  for (unsigned int round = 1; round != ROUNDS_192; ++round) {
    temp[0] = _mm_aesenc_si128(temp[0], rk[round]);
    temp[1] = _mm_aesenc_si128(temp[1], rk[round]);
  }
  temp[0] = _mm_aesenclast_si128(temp[0], rk[ROUNDS_192]);
  temp[1] = _mm_aesenclast_si128(temp[1], rk[ROUNDS_192]);
  _mm_storeu_si128((__m128i_u*)output, temp[0]);
  _mm_storeu_si128((__m128i_u*)(output + IV_SIZE), temp[1]);
}

ATTR_TARGET_AESNI static void owf_256_aesni(const uint8_t* key, const uint8_t* input,
                                            uint8_t* output) {
  __m128i rk[ROUNDS_256 + 1];
  aes256_expand_key_aesni(rk, key);

  __m128i temp[2];
  temp[1] = _mm_loadu_si128((const __m128i_u*)input);
  temp[0] = _mm_xor_si128(temp[1], rk[0]);
  temp[1] = _mm_xor_si128(temp[0], _mm_setr_epi32(1, 0, 0, 0));
  for (unsigned int round = 1; round != ROUNDS_256; ++round) {
    temp[0] = _mm_aesenc_si128(temp[0], rk[round]);
    temp[1] = _mm_aesenc_si128(temp[1], rk[round]);
  }
  temp[0] = _mm_aesenclast_si128(temp[0], rk[ROUNDS_256]);
  temp[1] = _mm_aesenclast_si128(temp[1], rk[ROUNDS_256]);
  _mm_storeu_si128((__m128i_u*)output, temp[0]);
  _mm_storeu_si128((__m128i_u*)(output + IV_SIZE), temp[1]);
}

ATTR_TARGET_AESNI static void owf_em_128_aesni(const uint8_t* key, const uint8_t* input,
                                               uint8_t* output) {
  __m128i rk[ROUNDS_128 + 1];
  aes128_expand_key_aesni(rk, input);

  __m128i mkey = _mm_loadu_si128((const __m128i_u*)key);
  __m128i m    = _mm_xor_si128(mkey, rk[0]);
  for (unsigned int round = 1; round != ROUNDS_128; ++round) {
    m = _mm_aesenc_si128(m, rk[round]);
  }
  m = _mm_aesenclast_si128(m, rk[ROUNDS_128]);
  m = _mm_xor_si128(m, mkey);
  _mm_storeu_si128((__m128i_u*)output, m);
}

#else /* PRG */

ATTR_TARGET_AESNI ATTR_ALWAYS_INLINE static inline __m128i sse2_increment_iv(__m128i iv) {
  return _mm_add_epi32(iv, _mm_set_epi32(0, 0, 0, 1));
}

ATTR_TARGET_AESNI static void prg_aesni_128(const uint8_t* key, const uint8_t* iv, uint8_t* out,
                                            size_t outlen) {
  __m128i rk[ROUNDS_128 + 1];
  aes128_expand_key_aesni(rk, key);

  __m128i miv = _mm_loadu_si128((const __m128i_u*)iv);
  for (size_t idx = 0; idx < outlen / IV_SIZE; idx += 1, out += IV_SIZE) {
    __m128i m = _mm_xor_si128(miv, rk[0]);
    for (unsigned int round = 1; round != ROUNDS_128; ++round) {
      m = _mm_aesenc_si128(m, rk[round]);
    }
    m = _mm_aesenclast_si128(m, rk[ROUNDS_128]);
    _mm_storeu_si128((__m128i_u*)out, m);
    miv = sse2_increment_iv(miv);
  }

  if (outlen % IV_SIZE) {
    __m128i m = _mm_xor_si128(miv, rk[0]);
    for (unsigned int round = 1; round != ROUNDS_128; ++round) {
      m = _mm_aesenc_si128(m, rk[round]);
    }
    m = _mm_aesenclast_si128(m, rk[ROUNDS_128]);

    uint8_t last_block[IV_SIZE];
    _mm_storeu_si128((__m128i_u*)last_block, m);

    memcpy(out, last_block, outlen % IV_SIZE);
  }
}

ATTR_TARGET_AESNI static void prg_aesni_192(const uint8_t* key, uint8_t* iv, uint8_t* out,
                                            size_t outlen) {
  __m128i rk[ROUNDS_192 + 1];
  aes192_expand_key_aesni(rk, key);

  __m128i miv = _mm_loadu_si128((const __m128i_u*)iv);
  for (size_t idx = 0; idx < outlen / IV_SIZE; idx += 1, out += IV_SIZE) {
    __m128i m = _mm_xor_si128(miv, rk[0]);
    for (unsigned int round = 1; round != ROUNDS_192; ++round) {
      m = _mm_aesenc_si128(m, rk[round]);
    }
    m = _mm_aesenclast_si128(m, rk[ROUNDS_192]);
    _mm_storeu_si128((__m128i_u*)out, m);
    miv = sse2_increment_iv(miv);
  }

  if (outlen % IV_SIZE) {
    __m128i m = _mm_xor_si128(miv, rk[0]);
    for (unsigned int round = 1; round != ROUNDS_192; ++round) {
      m = _mm_aesenc_si128(m, rk[round]);
    }
    m = _mm_aesenclast_si128(m, rk[ROUNDS_192]);

    uint8_t last_block[IV_SIZE];
    _mm_storeu_si128((__m128i_u*)last_block, m);

    memcpy(out, last_block, outlen % IV_SIZE);
  }
}

ATTR_TARGET_AESNI static void prg_aesni_256(const uint8_t* key, uint8_t* iv, uint8_t* out,
                                            size_t outlen) {
  __m128i rk[ROUNDS_256 + 1];
  aes256_expand_key_aesni(rk, key);

  __m128i miv = _mm_loadu_si128((const __m128i_u*)iv);
  for (size_t idx = 0; idx < outlen / IV_SIZE; idx += 1, out += IV_SIZE) {
    __m128i m = _mm_xor_si128(miv, rk[0]);
    for (unsigned int round = 1; round != ROUNDS_256; ++round) {
      m = _mm_aesenc_si128(m, rk[round]);
    }
    m = _mm_aesenclast_si128(m, rk[ROUNDS_256]);
    _mm_storeu_si128((__m128i_u*)out, m);
    miv = sse2_increment_iv(miv);
  }

  if (outlen % IV_SIZE) {
    __m128i m = _mm_xor_si128(miv, rk[0]);
    for (unsigned int round = 1; round != ROUNDS_256; ++round) {
      m = _mm_aesenc_si128(m, rk[round]);
    }
    m = _mm_aesenclast_si128(m, rk[ROUNDS_256]);

    uint8_t last_block[IV_SIZE];
    _mm_storeu_si128((__m128i_u*)last_block, m);

    memcpy(out, last_block, outlen % IV_SIZE);
  }
}

#endif /* FAEST_OQS_AESNI_OWF */

#endif /* FAEST_OQS_AESNI_H */
