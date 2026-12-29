/*
 *  SPDX-License-Identifier: MIT
 */

/* AES-NI versions of the FAEST-EM-192 and FAEST-EM-256 one-way functions (Rijndael with
 * 192- and 256-bit blocks).
 *
 * The reference code of the NIST package has AES-NI versions of the other one-way functions,
 * but not of these two. The functions below are the FAEST authors' own code, taken unchanged
 * from owf.c of https://github.com/faest-sign/faest-ref, tag v3.0.3 (without its AVX2
 * variants). Included by owf.c after the AES-NI key schedules. */

#ifndef FAEST_OQS_EM_AESNI_H
#define FAEST_OQS_EM_AESNI_H

#include "aes.h"
#include "utils.h"

/* the Round-2 reference code has only the three-operand version */
#define xor_u8_array_inplace(a, b, len) xor_u8_array(a, b, a, len)

#if !defined(AES_ROUNDS_192)
#define AES_ROUNDS_192 12
#define AES_ROUNDS_256 14
#endif

static const uint8_t aes_round_constants[14] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40,
                                                0x80, 0x1b, 0x36, 0x6c, 0xd8, 0xab, 0x4d};

/* Two vectors per round; Rijndael-192 uses only the low half of the second. */
ATTR_TARGET_AESNI static void rijndael192_init_round_keys_aesni(__m128i* rk, const uint8_t* key) {
  __m128i first = _mm_loadu_si128((const __m128i_u*)key);
  __m128i tail  = _mm_loadu_si64(key + 16);
  rk[0]         = first;
  rk[1]         = tail;
  for (unsigned int r = 1; r <= AES_ROUNDS_192; ++r) {
    const __m128i core = _mm_xor_si128(_mm_shuffle_epi32(_mm_aeskeygenassist_si128(tail, 0), 0x55),
                                       _mm_set1_epi32(aes_round_constants[r - 1]));
    first              = _mm_xor_si128(aes128_keyexpand(first), core);
    tail =
        _mm_xor_si128(_mm_xor_si128(tail, _mm_slli_si128(tail, 4)), _mm_shuffle_epi32(first, 0xff));
    rk[2 * r]     = first;
    rk[2 * r + 1] = tail;
  }
}

ATTR_TARGET_AESNI static void rijndael256_init_round_keys_aesni(__m128i* rk, const uint8_t* key) {
  __m128i first  = _mm_loadu_si128((const __m128i_u*)key);
  __m128i second = _mm_loadu_si128((const __m128i_u*)(key + 16));
  rk[0]          = first;
  rk[1]          = second;
  for (unsigned int r = 1; r <= AES_ROUNDS_256; ++r) {
    const __m128i core =
        _mm_xor_si128(_mm_shuffle_epi32(_mm_aeskeygenassist_si128(second, 0), 0xff),
                      _mm_set1_epi32(aes_round_constants[r - 1]));
    first         = _mm_xor_si128(aes128_keyexpand(first), core);
    second        = _mm_xor_si128(aes128_keyexpand(second),
                                  _mm_shuffle_epi32(_mm_aeskeygenassist_si128(first, 0), 0xaa));
    rk[2 * r]     = first;
    rk[2 * r + 1] = second;
  }
}

/* Pre-permute the two registers so AESENC's four-column ShiftRows becomes
 * Rijndael's six-column ShiftRows. Only the low two columns of second are live.
 * The first register's rows select columns (0,1,2,3), (4,1,2,3),
 * (4,5,2,3), and (4,5,0,3), respectively, before AES ShiftRows. */
ATTR_TARGET_AESNI static inline void rijndael192_permute(__m128i* first, __m128i* second) {
  const __m128i a    = *first;
  const __m128i b    = *second;
  const __m128i high = _mm_slli_si128(a, 8);

  *first = _mm_or_si128(
      _mm_and_si128(a, _mm_set_epi32(-1, 0x00ffffff, 0x0000ffff, 0x000000ff)),
      _mm_or_si128(_mm_and_si128(b, _mm_set_epi32(0, 0, (int)0xffff0000u, (int)0xffffff00u)),
                   _mm_and_si128(high, _mm_set_epi32(0, (int)0xff000000u, 0, 0))));
  *second = _mm_or_si128(
      _mm_and_si128(b, _mm_set_epi32(0, 0, 0x0000ffff, 0x000000ff)),
      _mm_or_si128(_mm_and_si128(high, _mm_set_epi32((int)0xffff0000u, 0x00ffff00, 0, 0)),
                   _mm_and_si128(_mm_srli_si128(a, 8), _mm_set_epi32(0, 0, 0, (int)0xff000000u))));
}

/* Rijndael-256 shifts rows by (0, 1, 3, 4). Exchange selected bytes between
 * halves, then rotate the last two rows by one column before AESENC. */
ATTR_TARGET_AESNI static inline void rijndael256_permute(__m128i* first, __m128i* second) {
  const __m128i swap = _mm_and_si128(
      _mm_xor_si128(*first, *second),
      _mm_set_epi32((int)0xff000000u, (int)0xffff0000u, (int)0xffff0000u, (int)0xffffff00u));
  const __m128i a        = _mm_xor_si128(*first, swap);
  const __m128i b        = _mm_xor_si128(*second, swap);
  const __m128i low_rows = _mm_set1_epi32(0x0000ffff);

  *first  = _mm_or_si128(_mm_and_si128(a, low_rows),
                         _mm_andnot_si128(low_rows, _mm_shuffle_epi32(a, 0x39)));
  *second = _mm_or_si128(_mm_and_si128(b, low_rows),
                         _mm_andnot_si128(low_rows, _mm_shuffle_epi32(b, 0x39)));
}

ATTR_TARGET_AESNI static void
rijndael192_encrypt_block_aesni(const __m128i* rk, const uint8_t* plaintext, uint8_t* ciphertext) {
  __m128i first  = _mm_xor_si128(_mm_loadu_si128((const __m128i_u*)plaintext), rk[0]);
  __m128i second = _mm_xor_si128(_mm_loadu_si64(plaintext + 16), rk[1]);
  for (unsigned int r = 1; r < AES_ROUNDS_192; ++r) {
    rijndael192_permute(&first, &second);
    first  = _mm_aesenc_si128(first, rk[2 * r]);
    second = _mm_aesenc_si128(second, rk[2 * r + 1]);
  }

  rijndael192_permute(&first, &second);
  first  = _mm_aesenclast_si128(first, rk[2 * AES_ROUNDS_192]);
  second = _mm_aesenclast_si128(second, rk[2 * AES_ROUNDS_192 + 1]);
  _mm_storeu_si128((__m128i_u*)ciphertext, first);
  _mm_storel_epi64((__m128i*)(ciphertext + 16), second);
}

ATTR_TARGET_AESNI static void
rijndael256_encrypt_block_aesni(const __m128i* rk, const uint8_t* plaintext, uint8_t* ciphertext) {
  __m128i first  = _mm_xor_si128(_mm_loadu_si128((const __m128i_u*)plaintext), rk[0]);
  __m128i second = _mm_xor_si128(_mm_loadu_si128((const __m128i_u*)(plaintext + 16)), rk[1]);
  for (unsigned int r = 1; r < AES_ROUNDS_256; ++r) {

    rijndael256_permute(&first, &second);
    first  = _mm_aesenc_si128(first, rk[2 * r]);
    second = _mm_aesenc_si128(second, rk[2 * r + 1]);
  }
  rijndael256_permute(&first, &second);
  first  = _mm_aesenclast_si128(first, rk[2 * AES_ROUNDS_256]);
  second = _mm_aesenclast_si128(second, rk[2 * AES_ROUNDS_256 + 1]);
  _mm_storeu_si128((__m128i_u*)ciphertext, first);
  _mm_storeu_si128((__m128i_u*)(ciphertext + 16), second);
}

ATTR_TARGET_AESNI static void owf_em_192_aesni(const uint8_t* key, const uint8_t* input,
                                               uint8_t* output) {
  __m128i round_keys[2 * (AES_ROUNDS_192 + 1)];
  rijndael192_init_round_keys_aesni(round_keys, input);
  rijndael192_encrypt_block_aesni(round_keys, key, output);
  xor_u8_array_inplace(output, key, 24);
}

ATTR_TARGET_AESNI static void owf_em_256_aesni(const uint8_t* key, const uint8_t* input,
                                               uint8_t* output) {
  __m128i round_keys[2 * (AES_ROUNDS_256 + 1)];
  rijndael256_init_round_keys_aesni(round_keys, input);
  rijndael256_encrypt_block_aesni(round_keys, key, output);
  xor_u8_array_inplace(output, key, 32);
}

#endif
