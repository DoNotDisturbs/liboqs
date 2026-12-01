// SPDX-License-Identifier: MIT
//
// liboqs replacement for src/prim.c of the QR-UOV Round-3 package: SHAKE128/256 via
// liboqs' OQS_SHA3 incremental API, AES-128-CTR via liboqs' OQS_AES128 (or, for the
// avx2 implementation, via the package's own AES-NI code in x86aesni.c, exactly as in
// the package). Semantics match the package's OpenSSL implementation: the AES-CTR
// counter block is iv(8 bytes) || 0^8 and is incremented as a big-endian integer.

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include <oqs/aes.h>
#include <oqs/common.h>
#include <oqs/sha3.h>

#include "prim.h"
#if defined(PRIM_AES_BACKEND_X86AESNI)
#include "x86aesni.h"
#endif // PRIM_AES_BACKEND_X86AESNI

void shake256_init(shake256 *ctx)
{
    OQS_SHA3_shake256_inc_init(&ctx->ctx);
    ctx->squeezing = 0;
}

void shake256_reset(shake256 *ctx)
{
    OQS_SHA3_shake256_inc_ctx_reset(&ctx->ctx);
    ctx->squeezing = 0;
}

void shake256_update(shake256 *ctx, const uint8_t *data, size_t size)
{
    OQS_SHA3_shake256_inc_absorb(&ctx->ctx, data, size);
}

void shake256_digestfinal(shake256 *ctx, uint8_t *dst, size_t size)
{
    OQS_SHA3_shake256_inc_finalize(&ctx->ctx);
    OQS_SHA3_shake256_inc_squeeze(dst, size, &ctx->ctx);
    ctx->squeezing = 1;
}

void shake256_squeeze(shake256 *ctx, uint8_t *dst, size_t size)
{
    if (!ctx->squeezing) {
        OQS_SHA3_shake256_inc_finalize(&ctx->ctx);
        ctx->squeezing = 1;
    }
    OQS_SHA3_shake256_inc_squeeze(dst, size, &ctx->ctx);
}

void shake256_free(shake256 *ctx)
{
    OQS_SHA3_shake256_inc_ctx_release(&ctx->ctx);
}

void shake128_init(shake128 *ctx)
{
    OQS_SHA3_shake128_inc_init(&ctx->ctx);
}

void shake128_update(shake128 *ctx, const uint8_t *data, size_t size)
{
    OQS_SHA3_shake128_inc_absorb(&ctx->ctx, data, size);
}

void shake128_digestfinal(shake128 *ctx, uint8_t *dst, size_t size)
{
    OQS_SHA3_shake128_inc_finalize(&ctx->ctx);
    OQS_SHA3_shake128_inc_squeeze(dst, size, &ctx->ctx);
}

void shake128_free(shake128 *ctx)
{
    OQS_SHA3_shake128_inc_ctx_release(&ctx->ctx);
}

#if defined(PRIM_AES_BACKEND_X86AESNI)
void aes128ctr_init(aes128 *ctx, const uint8_t key[16])
{
    AES128_Key_Expansion(ctx->round_keys, key);
}

void aes128ctr_stream(aes128 *ctx, const uint8_t iv[8], uint8_t *dst, size_t size)
{
    const size_t blocks = size / 16u;
    const size_t tail = size % 16u;
    uint8_t nonce[16] = {0};
    memcpy(nonce, iv, 8);

    if (blocks != 0) {
        if (blocks > ULONG_MAX) abort();
        AES128_CTR_Stream(dst, (unsigned long)blocks, ctx->round_keys, nonce, 0);
    }
    if (tail != 0) {
        uint8_t tail_block[16];
        if (blocks > UINT32_MAX) abort();
        AES128_CTR_Stream(tail_block, 1, ctx->round_keys, nonce, (uint32_t)blocks);
        memcpy(dst + (blocks * 16u), tail_block, tail);
    }
}

void aes128ctr_free(aes128 *ctx)
{
    OQS_MEM_cleanse(ctx->round_keys, sizeof(ctx->round_keys));
}
#else
void aes128ctr_init(aes128 *ctx, const uint8_t key[16])
{
    OQS_AES128_CTR_inc_init(key, &ctx->schedule);
}

void aes128ctr_stream(aes128 *ctx, const uint8_t iv[8], uint8_t *dst, size_t size)
{
    uint8_t ctr_iv[16] = {0};
    if (size == 0) return;
    // liboqs increments the low 32 bits of the counter block; QR-UOV never streams
    // 2^32 or more blocks under one IV, so this equals OpenSSL's 128-bit CTR.
    if (size / 16u >= ((size_t)1 << 32)) abort();
    memcpy(ctr_iv, iv, 8);
    OQS_AES128_CTR_inc_stream_iv(ctr_iv, sizeof(ctr_iv), ctx->schedule, dst, size);
}

void aes128ctr_free(aes128 *ctx)
{
    OQS_AES128_free_schedule(ctx->schedule);
    ctx->schedule = NULL;
}
#endif // PRIM_AES_BACKEND_X86AESNI
