// SPDX-License-Identifier: MIT
//
// liboqs adapter for SDitH: exposes one parameter set (selected at compile time
// through SDITH_OQS_PARAMS / SDITH_OQS_SET) with the detached NIST-style signature
// API expected by liboqs. Mirrors generator/sign.c of the NIST package (same
// randomness consumption, hence identical KATs), but without message copies.

#include <stdint.h>
#include <stdlib.h>

#include <oqs/oqs.h>

#include "sdith_signature.h"

#define SDITH_OQS_PASTE5(a, b, c, d, e) a##b##c##d##e
#define SDITH_OQS_XPASTE5(a, b, c, d, e) SDITH_OQS_PASTE5(a, b, c, d, e)
#define SDITH_OQS_API(fn) SDITH_OQS_XPASTE5(sdith_oqs_, SDITH_OQS_IMPL, _, SDITH_OQS_SET, _##fn)

int SDITH_OQS_API(keypair)(uint8_t *pk, uint8_t *sk);
int SDITH_OQS_API(signature)(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk);
int SDITH_OQS_API(verify)(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk);

int SDITH_OQS_API(keypair)(uint8_t *pk, uint8_t *sk) {
	const uint64_t entropy_bytes = sdith_keygen_entropy_bytes(&SDITH_OQS_PARAMS);
	const uint64_t tmp_bytes = sdith_keygen_tmp_bytes(&SDITH_OQS_PARAMS);
	uint8_t *entropy = OQS_MEM_malloc(entropy_bytes);
	uint8_t *tmp_space = OQS_MEM_malloc(tmp_bytes);
	if (entropy == NULL || tmp_space == NULL) {
		OQS_MEM_secure_free(entropy, entropy_bytes);
		OQS_MEM_secure_free(tmp_space, tmp_bytes);
		return -1;
	}
	OQS_randombytes(entropy, entropy_bytes);
	sdith_keygen(&SDITH_OQS_PARAMS, sk, pk, entropy, tmp_space);
	OQS_MEM_secure_free(tmp_space, tmp_bytes);
	OQS_MEM_secure_free(entropy, entropy_bytes);
	return 0;
}

int SDITH_OQS_API(signature)(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk) {
	const uint64_t entropy_bytes = sdith_signature_entropy_bytes(&SDITH_OQS_PARAMS);
	const uint64_t tmp_bytes = sdith_signature_tmp_bytes(&SDITH_OQS_PARAMS);
	uint8_t *entropy = OQS_MEM_malloc(entropy_bytes);
	uint8_t *tmp_space = OQS_MEM_malloc(tmp_bytes);
	if (entropy == NULL || tmp_space == NULL) {
		OQS_MEM_secure_free(entropy, entropy_bytes);
		OQS_MEM_secure_free(tmp_space, tmp_bytes);
		return -1;
	}
	OQS_randombytes(entropy, entropy_bytes);
	sdith_sign(&SDITH_OQS_PARAMS, sig, m, mlen, sk, entropy, tmp_space);
	*siglen = sdith_signature_bytes(&SDITH_OQS_PARAMS);
	OQS_MEM_secure_free(tmp_space, tmp_bytes);
	OQS_MEM_secure_free(entropy, entropy_bytes);
	return 0;
}

int SDITH_OQS_API(verify)(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk) {
	if (siglen != sdith_signature_bytes(&SDITH_OQS_PARAMS)) {
		return -1;
	}
	const uint64_t tmp_bytes = sdith_verify_tmp_bytes(&SDITH_OQS_PARAMS);
	uint8_t *tmp_space = OQS_MEM_malloc(tmp_bytes);
	if (tmp_space == NULL) {
		return -1;
	}
	uint8_t res = sdith_verify(&SDITH_OQS_PARAMS, sig, m, mlen, pk, tmp_space);
	OQS_MEM_insecure_free(tmp_space);
	return res ? 0 : -1;
}
