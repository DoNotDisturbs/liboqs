// SPDX-License-Identifier: MIT
//
// liboqs adapter for QR-UOV: exposes one parameter set / PRG variant (selected at
// compile time through the QRUOV_* compile options) with the detached NIST-style
// signature API expected by liboqs. Mirrors src/ref/sign.c of the package (same
// randomness consumption, hence identical KATs), with the public matrix P3 on the
// heap (64-byte aligned, as the SIMD matrix types require) instead of in a static
// buffer (sign.c notes that the static buffer is not thread-safe), and without the
// message copies of the signed-message API.

#include <stddef.h>
#include <stdint.h>

#include <oqs/oqs.h>

#include "qruov.h"

#define QRUOV_OQS_API(fn) QRUOV_OQS_PASTE(QRUOV_OQS_API_PREFIX, fn)

/* sizes as computed by the package's api_h_gen.c */
#define QRUOV_OQS_SECRETKEYBYTES (QRUOV_SEED_LEN * 2)
#define QRUOV_OQS_PUBLICKEYBYTES (QRUOV_SEED_LEN + BITS2BYTES(QRUOV_ceil_log_2_q * QRUOV_L * ((QRUOV_M * (QRUOV_M + 1)) / 2) * QRUOV_m))
#define QRUOV_OQS_BYTES (QRUOV_SALT_LEN + BITS2BYTES(QRUOV_ceil_log_2_q * QRUOV_n))

/* OQS_MEM_aligned_alloc needs a size that is a multiple of the alignment
 * (C11 aligned_alloc; macOS returns NULL otherwise). */
#define QRUOV_OQS_P3_ALLOC_SIZE ((sizeof(QRUOV_P3) + 63) & ~(size_t)63)

int QRUOV_OQS_API(keypair)(uint8_t *pk, uint8_t *sk);
int QRUOV_OQS_API(signature)(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk);
int QRUOV_OQS_API(verify)(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk);

int QRUOV_OQS_API(keypair)(uint8_t *pk, uint8_t *sk) {
	QRUOV_SEED seed_sk;
	QRUOV_SEED seed_pk;
	QRUOV_P3 *P3 = OQS_MEM_aligned_alloc(64, QRUOV_OQS_P3_ALLOC_SIZE);
	if (P3 == NULL) {
		return OQS_ERROR;
	}
	OQS_randombytes(seed_sk, QRUOV_SEED_LEN);
	OQS_randombytes(seed_pk, QRUOV_SEED_LEN);

	QRUOV_KeyGen(seed_sk, seed_pk, *P3);

	size_t sk_pool_bits = 0;
	store_QRUOV_SEED(seed_sk, sk, &sk_pool_bits);
	store_QRUOV_SEED(seed_pk, sk, &sk_pool_bits);

	size_t pk_pool_bits = 0;
	store_QRUOV_SEED(seed_pk, pk, &pk_pool_bits);
	store_QRUOV_P3(*P3, pk, &pk_pool_bits);

	OQS_MEM_aligned_free(P3);
	OQS_MEM_cleanse(seed_sk, sizeof(seed_sk));
	return OQS_SUCCESS;
}

int QRUOV_OQS_API(signature)(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk) {
	size_t sk_pool_bits = 0;
	QRUOV_SEED seed_sk;
	QRUOV_SEED seed_pk;
	restore_QRUOV_SEED(sk, &sk_pool_bits, seed_sk);
	restore_QRUOV_SEED(sk, &sk_pool_bits, seed_pk);

	QRUOV_SEED seed_y;
	QRUOV_SEED seed_r;
	QRUOV_SEED seed_sol;
	OQS_randombytes(seed_y, QRUOV_SEED_LEN);
	OQS_randombytes(seed_r, QRUOV_SEED_LEN);
	OQS_randombytes(seed_sol, QRUOV_SEED_LEN);

	QRUOV_SIGNATURE s;
	QRUOV_Sign(seed_sk, seed_pk, seed_y, seed_r, seed_sol, m, mlen, s);

	size_t sig_pool_bits = 0;
	store_QRUOV_SIGNATURE(s, sig, &sig_pool_bits);
	*siglen = QRUOV_OQS_BYTES;

	OQS_MEM_cleanse(seed_sk, sizeof(seed_sk));
	OQS_MEM_cleanse(seed_y, sizeof(seed_y));
	OQS_MEM_cleanse(seed_sol, sizeof(seed_sol));
	return OQS_SUCCESS;
}

int QRUOV_OQS_API(verify)(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk) {
	if (siglen != QRUOV_OQS_BYTES) {
		return OQS_ERROR;
	}
	QRUOV_P3 *P3 = OQS_MEM_aligned_alloc(64, QRUOV_OQS_P3_ALLOC_SIZE);
	if (P3 == NULL) {
		return OQS_ERROR;
	}
	size_t pk_pool_bits = 0;
	QRUOV_SEED seed_pk;
	restore_QRUOV_SEED(pk, &pk_pool_bits, seed_pk);
	restore_QRUOV_P3(pk, &pk_pool_bits, *P3);

	size_t sig_pool_bits = 0;
	QRUOV_SIGNATURE s;
	restore_QRUOV_SIGNATURE(sig, &sig_pool_bits, s);

	int ok = QRUOV_Verify(seed_pk, *P3, m, mlen, s);
	OQS_MEM_aligned_free(P3);
	return ok ? OQS_SUCCESS : OQS_ERROR;
}
