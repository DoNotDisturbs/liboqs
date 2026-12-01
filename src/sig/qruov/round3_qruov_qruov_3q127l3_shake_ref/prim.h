// SPDX-License-Identifier: MIT
//
// liboqs replacement for src/prim.h of the QR-UOV Round-3 package.
// Same API as the package's OpenSSL-based primitive layer, implemented on top of
// liboqs' SHA-3/SHAKE and AES (see prim_oqs.c). The x86 AES-NI backend of the
// avx2 implementation (PRIM_AES_BACKEND_X86AESNI) is kept as in the package.

#ifndef PRIM_H
#define PRIM_H

#include <stddef.h>
#include <stdint.h>

#include <oqs/sha3.h>

typedef struct shake256 {
    OQS_SHA3_shake256_inc_ctx ctx;
    int squeezing;
} shake256;

typedef struct shake128 {
    OQS_SHA3_shake128_inc_ctx ctx;
} shake128;

typedef struct aes128 {
#if defined(PRIM_AES_BACKEND_X86AESNI)
    // AES-128 round keys (11 x 16 bytes), 16-byte aligned for AES-NI loads.
    uint8_t round_keys[11 * 16] __attribute__((aligned(16)));
#else
    void *schedule;
#endif // PRIM_AES_BACKEND_X86AESNI
} aes128;

// Requires:
//   - message := update* -> digestfinal | update* -> squeeze*
//   - call order: init -> message -> (reset -> message)* -> free
void shake256_init(shake256 *ctx);
void shake256_reset(shake256 *ctx);
void shake256_update(shake256 *ctx, const uint8_t *data, size_t size);
void shake256_digestfinal(shake256 *ctx, uint8_t *dst, size_t size);
void shake256_squeeze(shake256 *ctx, uint8_t *dst, size_t size);
void shake256_free(shake256 *ctx);

// Requires: call order is init -> update* -> digestfinal -> free
void shake128_init(shake128 *ctx);
void shake128_update(shake128 *ctx, const uint8_t *data, size_t size);
void shake128_digestfinal(shake128 *ctx, uint8_t *dst, size_t size);
void shake128_free(shake128 *ctx);

// Requires: call order is init -> stream* -> free
void aes128ctr_init(aes128 *ctx, const uint8_t key[16]);
void aes128ctr_stream(aes128 *ctx, const uint8_t iv[8], uint8_t *dst, size_t size);
void aes128ctr_free(aes128 *ctx);

#endif // PRIM_H
