// SPDX-License-Identifier: MIT
//
// liboqs adapter for FAEST-EM-128s: maps the FAEST API (faest_em_128s.h) to the
// detached NIST-style signature API expected by liboqs.

#include <stddef.h>
#include <stdint.h>

#include "faest_em_128s.h"

int faest_em_128s_oqs_keypair(uint8_t *pk, uint8_t *sk) {
	return faest_em_128s_keygen(pk, sk);
}

int faest_em_128s_oqs_signature(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk) {
	*siglen = FAEST_EM_128S_SIGNATURE_SIZE;
	return faest_em_128s_sign(sk, m, mlen, sig, siglen);
}

int faest_em_128s_oqs_verify(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk) {
	if (siglen != FAEST_EM_128S_SIGNATURE_SIZE) {
		return -1;
	}
	return faest_em_128s_verify(pk, m, mlen, sig, siglen);
}
