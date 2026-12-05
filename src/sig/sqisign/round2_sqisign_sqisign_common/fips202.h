// SPDX-License-Identifier: Apache-2.0
// liboqs glue: replaces src/common/generic/include/fips202.h of the SQIsign package;
// SHAKE256 is provided by liboqs.

#ifndef FIPS202_H
#define FIPS202_H

#include <stddef.h>
#include <stdint.h>
#include <oqs/sha3.h>

typedef OQS_SHA3_shake256_inc_ctx shake256incctx;

static inline void
shake256_inc_init(shake256incctx *ctx)
{
    OQS_SHA3_shake256_inc_init(ctx);
}

static inline void
shake256_inc_absorb(shake256incctx *ctx, const uint8_t *input, size_t inlen)
{
    OQS_SHA3_shake256_inc_absorb(ctx, input, inlen);
}

static inline void
shake256_inc_finalize(shake256incctx *ctx)
{
    OQS_SHA3_shake256_inc_finalize(ctx);
}

// SQIsign (verification/ref/lvlx/common.c) squeezes every context exactly once after
// finalising it and then re-initialises or drops it, so the liboqs context (which owns
// heap memory) is released right after the squeeze.
static inline void
shake256_inc_squeeze(uint8_t *output, size_t outlen, shake256incctx *ctx)
{
    OQS_SHA3_shake256_inc_squeeze(output, outlen, ctx);
    OQS_SHA3_shake256_inc_ctx_release(ctx);
}

#endif
