// SPDX-License-Identifier: MIT
//
// liboqs adapter for the FAEST AVX2 implementation of FAEST-EM-128f: maps the NIST API of
// api.cpp (crypto_sign*, renamed per parameter set on the command line) to the detached
// signature API expected by liboqs. The NIST signed message is m || sig.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <oqs/common.h>

#include "api.h"

int faest_avx2_em_128f_oqs_keypair(uint8_t *pk, uint8_t *sk);
int faest_avx2_em_128f_oqs_signature(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk);
int faest_avx2_em_128f_oqs_verify(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk);

int faest_avx2_em_128f_oqs_keypair(uint8_t *pk, uint8_t *sk) {
	return crypto_sign_keypair(pk, sk);
}

int faest_avx2_em_128f_oqs_signature(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk) {
	unsigned long long smlen = 0;
	uint8_t *sm = OQS_MEM_malloc(mlen + CRYPTO_BYTES);
	int ret;
	if (sm == NULL) {
		return -1;
	}
	ret = crypto_sign(sm, &smlen, m, mlen, sk);
	if (ret == 0 && smlen == (unsigned long long) mlen + CRYPTO_BYTES) {
		memcpy(sig, sm + mlen, CRYPTO_BYTES);
		*siglen = CRYPTO_BYTES;
	} else {
		ret = -1;
	}
	// sm only holds the (public) message and signature
	OQS_MEM_insecure_free(sm);
	return ret;
}

int faest_avx2_em_128f_oqs_verify(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk) {
	unsigned long long mlen_out = 0;
	uint8_t *sm, *mout;
	int ret;
	if (siglen != CRYPTO_BYTES) {
		return -1;
	}
	sm = OQS_MEM_malloc(mlen + CRYPTO_BYTES);
	mout = OQS_MEM_malloc(mlen + CRYPTO_BYTES);
	if (sm == NULL || mout == NULL) {
		OQS_MEM_insecure_free(sm);
		OQS_MEM_insecure_free(mout);
		return -1;
	}
	memcpy(sm, m, mlen);
	memcpy(sm + mlen, sig, CRYPTO_BYTES);
	ret = crypto_sign_open(mout, &mlen_out, sm, (unsigned long long) mlen + CRYPTO_BYTES, pk);
	if (ret == 0 && mlen_out != (unsigned long long) mlen) {
		ret = -1;
	}
	OQS_MEM_insecure_free(sm);
	OQS_MEM_insecure_free(mout);
	return ret;
}
