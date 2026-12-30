// SPDX-License-Identifier: MIT
//
// liboqs integration of the x86 code of the SNOVA NIST Round-3 package
// (Additional_Implementations/GFNI and AVX2, which are the same sources with a
// different build switch): liboqs API on top of snova_rect.h, in place of the
// package's snova_core/snova.c and snova_rect_api.h. All other functions are static.

#include <oqs/oqs.h>

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "snova.h"
#include "ct_poison.h"
#include "secure_clear.h"
#include "gf16.h"
#include "gf16m.h"

#define SNOVA_DUDECT_RETRY_RESET() ((void)0)
#define SNOVA_DUDECT_RETRY_TICK()  ((void)0)

#include "snova_rect.h"

#define SNOVA_OQS_JOIN_(p, f) p##_##f
#define SNOVA_OQS_JOIN(p, f) SNOVA_OQS_JOIN_(p, f)
#define SNOVA_OQS(f) SNOVA_OQS_JOIN(SNOVA_OQS_PREFIX, f)

OQS_STATUS SNOVA_OQS(oqs_keypair)(uint8_t *pk, uint8_t *sk) {
	uint8_t seed[SEED_LENGTH_PUBLIC + SEED_LENGTH_PRIVATE];

	OQS_randombytes(seed, sizeof(seed));
	int res = rct_genkeys(pk, sk, seed);
	OQS_MEM_cleanse(seed, sizeof(seed));
	return res ? OQS_ERROR : OQS_SUCCESS;
}

OQS_STATUS SNOVA_OQS(oqs_sign)(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len,
                               const uint8_t *secret_key) {
	uint8_t digest[BYTES_DIGEST];
	uint8_t salt[BYTES_SALT];
	uint8_t sig[CRYPTO_BYTES_R];

	shake256(digest, BYTES_DIGEST, message, message_len);
	OQS_randombytes(salt, BYTES_SALT);
	if (rct_sign(secret_key, sig, digest, BYTES_DIGEST, salt)) {
		return OQS_ERROR;
	}
	memcpy(signature, sig, CRYPTO_BYTES_R);
	*signature_len = CRYPTO_BYTES_R;
	return OQS_SUCCESS;
}

/* Not inlined, as in the package, where rct_verify() has a second caller: GCC generates
 * up to 25% slower code when it merges it with the public key expansion. */
static __attribute__((noinline)) int verify_expanded(const rct_pk_t *pkx, const uint8_t *sig, const uint8_t *digest) {
	return rct_verify(pkx, sig, digest, BYTES_DIGEST);
}

OQS_STATUS SNOVA_OQS(oqs_verify)(const uint8_t *signature, size_t signature_len, const uint8_t *message,
                                 size_t message_len, const uint8_t *pk) {
	uint8_t digest[BYTES_DIGEST];
	_Alignas(64) rct_pk_t pkx;

	if (signature_len != CRYPTO_BYTES_R) {
		return OQS_ERROR;
	}
	if (rct_pk_expand(&pkx, pk)) {
		return OQS_ERROR;
	}
	shake256(digest, BYTES_DIGEST, message, message_len);
	return verify_expanded(&pkx, signature, digest) ? OQS_ERROR : OQS_SUCCESS;
}
