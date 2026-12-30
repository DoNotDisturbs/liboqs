// SPDX-License-Identifier: MIT
//
// liboqs integration of the SNOVA NIST Round-3 x86 code: the AES and SHAKE functions
// that the package takes from its own platforms/x86_avx2/aes_ni.c and third_party/,
// on top of liboqs' AES and SHA-3.

#ifndef SNOVA_OQS_SYMMETRIC_H
#define SNOVA_OQS_SYMMETRIC_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <oqs/aes.h>
#include <oqs/sha3.h>
#include <oqs/sha3x4.h>

typedef OQS_SHA3_shake256_inc_ctx keccak_ctx;

static inline void shake_init(keccak_ctx *c, int bits) {
	(void)bits; /* always 256 */
	OQS_SHA3_shake256_inc_init(c);
}

static inline void shake_absorb(keccak_ctx *c, const uint8_t *in, size_t inlen) {
	OQS_SHA3_shake256_inc_absorb(c, in, inlen);
}

static inline void shake_finalize(keccak_ctx *c) {
	OQS_SHA3_shake256_inc_finalize(c);
}

static inline void shake_squeeze(keccak_ctx *c, uint8_t *out, size_t outlen) {
	OQS_SHA3_shake256_inc_squeeze(out, outlen, c);
}

/* Added to the package's code after the last squeeze: liboqs contexts own memory. */
static inline void shake_release(keccak_ctx *c) {
	OQS_SHA3_shake256_inc_ctx_release(c);
}

static inline void shake256(uint8_t *out, size_t outlen, const uint8_t *in, size_t inlen) {
	OQS_SHA3_shake256(out, outlen, in, inlen);
}

#if SNOVA_PK_EXPAND_SHAKE
/* SHAKE128 CTR-XOF: block i is the first 168 bytes of SHAKE128(seed || le64(i)). */
static inline void snova_shake_opt(const uint8_t *seed, size_t input_bytes, uint64_t *output, size_t output_bytes) {
	enum { RATE = OQS_SHA3_SHAKE128_RATE };
	uint8_t in[4][16 + 8];
	uint8_t last[4][RATE];
	uint8_t *out = (uint8_t *)output;
	uint64_t block = 0;
	OQS_SHA3_shake128_x4_inc_ctx ctx;

	(void)input_bytes; /* always 16 */
	for (int i = 0; i < 4; i++) {
		memcpy(in[i], seed, 16);
	}
	OQS_SHA3_shake128_x4_inc_init(&ctx);
	while (output_bytes > 0) {
		const int whole = output_bytes >= 4 * (size_t)RATE;
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 8; j++) {
				in[i][16 + j] = (uint8_t)(block >> (8 * j));
			}
			block++;
		}
		OQS_SHA3_shake128_x4_inc_ctx_reset(&ctx);
		OQS_SHA3_shake128_x4_inc_absorb(&ctx, in[0], in[1], in[2], in[3], sizeof(in[0]));
		OQS_SHA3_shake128_x4_inc_finalize(&ctx);
		if (whole) {
			OQS_SHA3_shake128_x4_inc_squeeze(out, out + RATE, out + 2 * RATE, out + 3 * RATE, RATE, &ctx);
			out += 4 * (size_t)RATE;
			output_bytes -= 4 * (size_t)RATE;
		} else {
			OQS_SHA3_shake128_x4_inc_squeeze(last[0], last[1], last[2], last[3], RATE, &ctx);
			memcpy(out, last, output_bytes);
			output_bytes = 0;
		}
	}
	OQS_SHA3_shake128_x4_inc_ctx_release(&ctx);
}
#else
/* AES-128-CTR key stream with an all-zero initial counter block. */
static inline void aes128_ctr_zero(uint8_t *out, size_t outlen, const uint8_t key[16]) {
	const uint8_t iv[16] = {0};
	void *schedule = NULL;

	OQS_AES128_CTR_inc_init(key, &schedule);
	OQS_AES128_CTR_inc_stream_iv(iv, 12, schedule, out, outlen);
	OQS_AES128_free_schedule(schedule);
}
#endif

#endif
